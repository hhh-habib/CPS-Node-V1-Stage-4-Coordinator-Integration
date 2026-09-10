#include "NetworkManager.h"

#include <ESPmDNS.h>
#include <esp_wifi.h>

#include "NodeConfig.h"

void NetworkManager::begin() {
  loadCredentials();
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP_STA);
  WiFi.setHostname(NodeConfig::HOSTNAME);
  const IPAddress apAddress(NodeConfig::AP_IP[0], NodeConfig::AP_IP[1],
                            NodeConfig::AP_IP[2], NodeConfig::AP_IP[3]);
  const IPAddress apGateway(NodeConfig::AP_GATEWAY[0], NodeConfig::AP_GATEWAY[1],
                            NodeConfig::AP_GATEWAY[2], NodeConfig::AP_GATEWAY[3]);
  const IPAddress apSubnet(NodeConfig::AP_SUBNET[0], NodeConfig::AP_SUBNET[1],
                           NodeConfig::AP_SUBNET[2], NodeConfig::AP_SUBNET[3]);
  if (!WiFi.softAPConfig(apAddress, apGateway, apSubnet)) {
    Serial.println("[Network] ERROR: central Soft AP address configuration failed");
  }
  if (!WiFi.softAP(NodeConfig::AP_SSID, NodeConfig::AP_PASSWORD,
                   NodeConfig::AP_WIFI_CHANNEL)) {
    Serial.println("[Network] ERROR: central Soft AP startup failed");
  }

  WiFi.setSleep(false);
  wifi_ps_type_t sleepMode = WIFI_PS_MIN_MODEM;
  if (esp_wifi_get_ps(&sleepMode) != ESP_OK || sleepMode != WIFI_PS_NONE) {
    Serial.println("[Network] ERROR: WiFi sleep disable failed");
  }
  if (!WiFi.setTxPower(WIFI_POWER_19_5dBm)) {
    Serial.println("[Network] ERROR: WiFi TX power configuration failed");
  }
  if (esp_wifi_set_bandwidth(WIFI_IF_AP, WIFI_BW_HT20) != ESP_OK) {
    Serial.println("[Network] ERROR: Soft AP 20 MHz bandwidth configuration failed");
  }

  if (staConfigured_) beginAssociation();
  Serial.printf("[Network] Soft AP %s at %s, channel=%u, TX=19.5 dBm, sleep=OFF, bandwidth=20 MHz\n",
                NodeConfig::AP_SSID, apIp().c_str(), NodeConfig::AP_WIFI_CHANNEL);
}

void NetworkManager::update() {
  updateMdns();
  const uint32_t nowMs = millis();
  const wl_status_t status = WiFi.status();
  if (status == WL_CONNECTED) {
    associationActive_ = false;
    if (candidateActive_) {
      if (candidateConnectedMs_ == 0) candidateConnectedMs_ = nowMs;
      if (nowMs - candidateConnectedMs_ >= NodeConfig::WIFI_CANDIDATE_CONFIRM_MS) {
        promoteCandidate();
      }
    }
    return;
  }

  candidateConnectedMs_ = 0;
  if (candidateActive_) {
    if (status == WL_CONNECT_FAILED) {
      failCandidate("AUTH_FAILED");
    } else if (nowMs - candidateStartedMs_ >= NodeConfig::WIFI_CANDIDATE_TIMEOUT_MS) {
      failCandidate(status == WL_NO_SSID_AVAIL ? "NO_AP" : "CANDIDATE_TIMEOUT");
    }
    return;
  }

  if (!staConfigured_ || !reconnectEnabled_) {
    associationActive_ = false;
    return;
  }
  if (status == WL_CONNECT_FAILED) {
    associationActive_ = false;
    reconnectEnabled_ = false;
    lastError_ = "LKG_AUTH_FAILED_RETRY_SUPPRESSED";
    return;
  }
  if (lastConnectAttemptMs_ == 0 ||
      nowMs - lastConnectAttemptMs_ >= NodeConfig::WIFI_RETRY_INTERVAL_MS) {
    beginAssociation();
  }
}

bool NetworkManager::connectSta(const String& ssid, const String& password) {
  String cleanSsid = ssid;
  cleanSsid.trim();
  if (cleanSsid.isEmpty() || cleanSsid.length() > 32 || password.length() > 64) return false;
  const bool reuseStoredPassword = lkgAvailable_ && cleanSsid == lkgSsid_ && password.isEmpty();
  candidateSsid_ = cleanSsid;
  candidatePassword_ = reuseStoredPassword ? lkgPassword_ : password;
  staSsid_ = candidateSsid_;
  staPassword_ = candidatePassword_;
  staConfigured_ = true;
  candidateActive_ = true;
  candidateStartedMs_ = millis();
  candidateConnectedMs_ = 0;
  reconnectEnabled_ = true;
  lastError_ = "NONE";
  stopMdns();
  WiFi.disconnect(false, false);
  beginAssociation();
  return true;
}

void NetworkManager::disconnectSta(bool forgetCredentials) {
  if (forgetCredentials) {
    preferences_.begin("node-wifi", false);
    preferences_.clear();
    preferences_.end();
    lkgSsid_ = "";
    lkgPassword_ = "";
    lkgAvailable_ = false;
    lastError_ = "NONE";
  }
  candidateSsid_ = "";
  candidatePassword_ = "";
  candidateActive_ = false;
  candidateStartedMs_ = 0;
  candidateConnectedMs_ = 0;
  staSsid_ = lkgSsid_;
  staPassword_ = lkgPassword_;
  staConfigured_ = lkgAvailable_;
  WiFi.disconnect(false, forgetCredentials);
  reconnectEnabled_ = false;
  associationActive_ = false;
  lastConnectAttemptMs_ = forgetCredentials ? 0 : millis();
  stopMdns();
}

String NetworkManager::scanJson() {
  const int result = WiFi.scanComplete();
  if (!scanActive_) {
    WiFi.scanDelete();
    WiFi.scanNetworks(true, true);
    scanActive_ = true;
    return "{\"running\":true,\"networks\":[]}";
  }
  if (result == WIFI_SCAN_RUNNING) return "{\"running\":true,\"networks\":[]}";
  if (result < 0) {
    scanActive_ = false;
    return "{\"running\":false,\"error\":\"scan_failed\",\"networks\":[]}";
  }

  String json;
  json.reserve(128 + result * 80);
  json = "{\"running\":false,\"networks\":[";
  for (int i = 0; i < result; ++i) {
    if (i) json += ',';
    json += "{\"ssid\":\"" + jsonEscape(WiFi.SSID(i)) + "\",\"rssi\":" + String(WiFi.RSSI(i));
    json += ",\"channel\":" + String(WiFi.channel(i));
    json += ",\"secure\":";
    json += WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "false" : "true";
    json += '}';
  }
  json += "]}";
  WiFi.scanDelete();
  scanActive_ = false;
  return json;
}

bool NetworkManager::staConfigured() const { return staConfigured_; }
bool NetworkManager::staConnected() const { return WiFi.status() == WL_CONNECTED; }
const String& NetworkManager::staSsid() const { return staSsid_; }
String NetworkManager::staIp() const { return staConnected() ? WiFi.localIP().toString() : "0.0.0.0"; }
String NetworkManager::apIp() const { return WiFi.softAPIP().toString(); }
int NetworkManager::rssi() const { return staConnected() ? WiFi.RSSI() : 0; }
int NetworkManager::channel() const { return staConnected() ? WiFi.channel() : 0; }
uint8_t NetworkManager::apClients() const { return static_cast<uint8_t>(WiFi.softAPgetStationNum()); }
bool NetworkManager::mdnsActive() const { return mdnsActive_ && staConnected(); }
String NetworkManager::mdnsUrl() const { return mdnsActive() ? String("http://") + NodeConfig::HOSTNAME + ".local/" : ""; }
bool NetworkManager::candidateActive() const { return candidateActive_; }
bool NetworkManager::lastKnownGoodAvailable() const { return lkgAvailable_; }
bool NetworkManager::reconnectEnabled() const { return reconnectEnabled_; }
uint32_t NetworkManager::reconnectCount() const { return reconnectCount_; }
const char* NetworkManager::lastError() const { return lastError_; }

String NetworkManager::staStatusName() const {
  if (!staConfigured_) return "NOT_CONFIGURED";
  if (candidateActive_ && staConnected()) return "CONFIRMING_CANDIDATE";
  if (candidateActive_) return "CONNECTING_CANDIDATE";
  switch (WiFi.status()) {
    case WL_CONNECTED: return "CONNECTED";
    case WL_CONNECT_FAILED: return "AUTH_FAILED";
    case WL_NO_SSID_AVAIL: return "NO_AP";
    case WL_IDLE_STATUS: return associationActive_ ? "CONNECTING" : "DISCONNECTED";
    default: return associationActive_ ? "CONNECTING" : "DISCONNECTED";
  }
}

int NetworkManager::linkQualityPercent() const {
  if (!staConnected()) return 0;
  return constrain(2 * (rssi() + 100), 0, 100);
}

const char* NetworkManager::linkQualityLabel() const {
  const int quality = linkQualityPercent();
  if (!staConnected()) return "UNAVAILABLE";
  if (quality >= 80) return "EXCELLENT";
  if (quality >= 60) return "GOOD";
  if (quality >= 40) return "FAIR";
  return "WEAK";
}

bool NetworkManager::subnetOverlap() const {
  if (!staConnected()) return false;
  const IPAddress sta = WiFi.localIP();
  return sta[0] == NodeConfig::AP_IP[0] && sta[1] == NodeConfig::AP_IP[1] &&
         sta[2] == NodeConfig::AP_IP[2];
}

bool NetworkManager::legacyFallbackAllowed() const {
  return !staConnected() || apClients() > 0;
}

void NetworkManager::loadCredentials() {
  preferences_.begin("node-wifi", true);
  lkgSsid_ = preferences_.getString("ssid", "");
  lkgPassword_ = preferences_.getString("password", "");
  preferences_.end();
  lkgAvailable_ = !lkgSsid_.isEmpty();
  staSsid_ = lkgSsid_;
  staPassword_ = lkgPassword_;
  staConfigured_ = lkgAvailable_;
}

void NetworkManager::beginAssociation() {
  if (!staConfigured_) return;
  WiFi.begin(staSsid_.c_str(), staPassword_.c_str());
  associationActive_ = true;
  lastConnectAttemptMs_ = millis();
  ++reconnectCount_;
  Serial.printf("[Network] Connecting STA to %s\n", staSsid_.c_str());
}

void NetworkManager::promoteCandidate() {
  preferences_.begin("node-wifi", false);
  preferences_.putString("ssid", candidateSsid_);
  preferences_.putString("password", candidatePassword_);
  preferences_.end();
  lkgSsid_ = candidateSsid_;
  lkgPassword_ = candidatePassword_;
  lkgAvailable_ = true;
  candidateSsid_ = "";
  candidatePassword_ = "";
  candidateActive_ = false;
  candidateStartedMs_ = 0;
  candidateConnectedMs_ = 0;
  lastError_ = "NONE";
}

void NetworkManager::failCandidate(const char* reason) {
  lastError_ = reason;
  candidateSsid_ = "";
  candidatePassword_ = "";
  candidateActive_ = false;
  candidateStartedMs_ = 0;
  candidateConnectedMs_ = 0;
  WiFi.disconnect(false, false);
  staSsid_ = lkgSsid_;
  staPassword_ = lkgPassword_;
  staConfigured_ = lkgAvailable_;
  associationActive_ = false;
  reconnectEnabled_ = lkgAvailable_;
  lastConnectAttemptMs_ = 0;
  if (lkgAvailable_) beginAssociation();
}

void NetworkManager::stopMdns() {
  if (mdnsActive_) MDNS.end();
  mdnsActive_ = false;
}

void NetworkManager::updateMdns() {
  if (!staConnected()) {
    stopMdns();
    return;
  }
  const uint32_t nowMs = millis();
  if (!mdnsActive_ && (lastMdnsAttemptMs_ == 0 || nowMs - lastMdnsAttemptMs_ >= 5000)) {
    lastMdnsAttemptMs_ = nowMs;
    mdnsActive_ = MDNS.begin(NodeConfig::HOSTNAME);
    if (mdnsActive_) MDNS.addService("http", "tcp", 80);
  }
}

String NetworkManager::jsonEscape(const String& value) {
  String result;
  result.reserve(value.length() + 4);
  for (size_t i = 0; i < value.length(); ++i) {
    const char c = value.charAt(i);
    if (c == '"' || c == '\\') result += '\\';
    if (static_cast<uint8_t>(c) >= 0x20) result += c;
  }
  return result;
}
