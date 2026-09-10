#include "CommunicationManager.h"

#include "NodeConfig.h"

CommunicationManager::CommunicationManager(NetworkManager& network,
                                           TelemetryManager& telemetry,
                                           PikuController& pikuController,
                                           PeerRegistry& peers)
    : server_(80),
      network_(network),
      telemetry_(telemetry),
      pikuController_(pikuController),
      peers_(peers) {}

void CommunicationManager::begin() {
  dashboard_.registerRoutes(server_);
  server_.on("/api/telemetry", HTTP_GET, [this]() { handleTelemetry(); });
  server_.on("/api/ping", HTTP_GET, [this]() { handlePing(); });
  server_.on("/api/wifi/scan", HTTP_GET, [this]() { handleWifiScan(); });
  server_.on("/api/wifi/connect", HTTP_POST, [this]() { handleWifiConnect(); });
  server_.on("/api/wifi/disconnect", HTTP_POST, [this]() { handleWifiDisconnect(false); });
  server_.on("/api/wifi/forget", HTTP_POST, [this]() { handleWifiDisconnect(true); });
  server_.on("/api/piku21/drive", HTTP_POST, [this]() { handlePikuDrive(); });
  server_.on("/api/piku21/stop", HTTP_POST, [this]() { handlePikuStop(); });
  server_.on("/api/piku21/speed", HTTP_POST, [this]() { handlePikuSpeed(); });
  server_.on("/api/peers", HTTP_GET, [this]() { handlePeers(); });
  server_.on("/api/peers/register", HTTP_POST, [this]() { handlePeerRegistration(); });
  server_.on("/api/peers/override", HTTP_POST, [this]() { handlePeerOverride(false); });
  server_.on("/api/peers/override/clear", HTTP_POST, [this]() { handlePeerOverride(true); });
  server_.on("/api/peers/health", HTTP_POST, [this]() { handlePeerHealth(); });
  server_.on("/api/control/session", HTTP_POST, [this]() { handleControlSession(); });
  server_.onNotFound([this]() { sendApiError(404, "not_found"); });
  server_.begin();
  Serial.println("[Communication] Priority HTTP coordinator server started");
}

void CommunicationManager::update() {
  peers_.update(network_.legacyFallbackAllowed());
  server_.handleClient();
  stats_.httpTimeouts = server_.timeoutCount();
  stats_.parserTimeouts = server_.parserTimeoutCount();
}

bool CommunicationManager::consumeControlActivity() {
  const bool active = controlActivityPending_;
  controlActivityPending_ = false;
  return active;
}

bool CommunicationManager::coordinatorControlActive() const {
  if (pikuController_.controllerLeaseActive()) return true;
  const uint32_t nowMs = millis();
  for (uint8_t i = 0; i < 2; ++i) {
    if (directControlRenewedMs_[i] &&
        nowMs - directControlRenewedMs_[i] <= NodeConfig::DIRECT_CONTROL_SESSION_TIMEOUT_MS) {
      return true;
    }
  }
  return false;
}

const CommunicationStats& CommunicationManager::stats() const { return stats_; }

void CommunicationManager::handleTelemetry() {
  ++stats_.telemetryFramesServed;
  server_.sendHeader("Access-Control-Allow-Origin", "*");
  server_.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
  server_.send(200, "application/json", telemetry_.buildJson(stats_));
}

void CommunicationManager::handlePing() {
  ++stats_.pingRequests;
  const String body = String("{\"ok\":true,\"node_id\":\"") + NodeConfig::NODE_ID +
                      "\",\"node_ms\":" + millis() +
                      ",\"telemetry_seq\":" + telemetry_.sequence() +
                      ",\"telemetry_age_ms\":" + telemetry_.frameAgeMs() + "}";
  server_.sendHeader("Access-Control-Allow-Origin", "*");
  server_.sendHeader("Cache-Control", "no-store");
  server_.send(200, "application/json", body);
}

void CommunicationManager::handleWifiScan() {
  ++stats_.wifiRequests;
  if (rejectProvisioningDuringControl()) return;
  server_.sendHeader("Cache-Control", "no-store");
  server_.send(200, "application/json", network_.scanJson());
}

void CommunicationManager::handleWifiConnect() {
  ++stats_.wifiRequests;
  if (rejectProvisioningDuringControl()) return;
  if (!server_.hasArg("ssid")) {
    sendApiError(400, "missing_ssid");
    return;
  }
  const String password = server_.hasArg("password") ? server_.arg("password") : "";
  if (!network_.connectSta(server_.arg("ssid"), password)) {
    sendApiError(400, "invalid_credentials_format");
    return;
  }
  server_.send(202, "application/json",
               "{\"ok\":true,\"status\":\"CONNECTING_CANDIDATE\",\"persisted\":false}");
}

void CommunicationManager::handleWifiDisconnect(bool forget) {
  ++stats_.wifiRequests;
  if (rejectProvisioningDuringControl()) return;
  network_.disconnectSta(forget);
  server_.send(200, "application/json", forget
      ? "{\"ok\":true,\"status\":\"FORGOTTEN\"}"
      : "{\"ok\":true,\"status\":\"DISCONNECTED\",\"lkg_preserved\":true}");
}

void CommunicationManager::handlePikuDrive() {
  ++stats_.pikuControlRequests;
  noteControlActivity();
  if (!server_.hasArg("command")) {
    sendApiError(400, "missing_command");
    return;
  }
  const RadioCommand command = parseMovementCommand(server_.arg("command"));
  bool rfAck = false;
  switch (command) {
    case RadioCommand::Forward: rfAck = pikuController_.forward(); break;
    case RadioCommand::Backward: rfAck = pikuController_.backward(); break;
    case RadioCommand::Left: rfAck = pikuController_.left(); break;
    case RadioCommand::Right: rfAck = pikuController_.right(); break;
    default:
      sendApiError(400, "invalid_drive_command");
      return;
  }
  sendPikuResult(PikuController::commandName(command), rfAck,
                 pikuController_.lastDriveRequestTransmitted());
}

void CommunicationManager::handlePikuStop() {
  ++stats_.pikuControlRequests;
  noteControlActivity();
  // Safety ordering is deliberate: clear the lease and transmit STOP before
  // allocating/formatting the HTTP response body.
  const bool rfAck = pikuController_.stop();
  sendPikuResult("STOP", rfAck);
}

void CommunicationManager::handlePikuSpeed() {
  ++stats_.pikuControlRequests;
  noteControlActivity();
  if (!server_.hasArg("percent")) {
    sendApiError(400, "missing_percent");
    return;
  }
  uint8_t percent = 0;
  if (!parseClampedPercent(server_.arg("percent"), percent)) {
    sendApiError(400, "invalid_percent");
    return;
  }
  sendPikuResult("SPEED", pikuController_.speed(percent));
}

void CommunicationManager::handlePeers() {
  ++stats_.peerRequests;
  server_.sendHeader("Cache-Control", "no-store");
  server_.send(200, "application/json",
               peers_.buildJson(network_.legacyFallbackAllowed()));
}

void CommunicationManager::handlePeerRegistration() {
  ++stats_.peerRequests;
  if (!server_.hasArg("node_id")) {
    sendApiError(400, "missing_node_id");
    return;
  }
  uint32_t uptimeMs = 0;
  if (server_.hasArg("uptime_ms") && !parseUint32(server_.arg("uptime_ms"), uptimeMs)) {
    sendApiError(400, "invalid_uptime_ms");
    return;
  }
  const String schema = server_.hasArg("schema_version") ? server_.arg("schema_version") : "";
  const String capabilities = server_.hasArg("capabilities") ? server_.arg("capabilities") : "";
  const IPAddress remoteIp = server_.client().remoteIP();
  if (!peers_.registerPeer(server_.arg("node_id"), remoteIp, schema,
                           capabilities, uptimeMs)) {
    sendApiError(400, "registration_rejected");
    return;
  }
  peers_.update(network_.legacyFallbackAllowed());
  server_.send(200, "application/json",
               String("{\"ok\":true,\"node_id\":\"") + server_.arg("node_id") +
               "\",\"source\":\"REGISTRATION\"}");
}

void CommunicationManager::handlePeerOverride(bool clear) {
  ++stats_.peerRequests;
  if (rejectProvisioningDuringControl()) return;
  if (!server_.hasArg("node_id")) {
    sendApiError(400, "missing_node_id");
    return;
  }
  const bool accepted = clear
      ? peers_.clearManualOverride(server_.arg("node_id"))
      : server_.hasArg("ip") &&
        peers_.setManualOverride(server_.arg("node_id"), server_.arg("ip"));
  if (!accepted) {
    sendApiError(400, clear ? "unknown_peer" : "invalid_private_ipv4");
    return;
  }
  peers_.update(network_.legacyFallbackAllowed());
  server_.send(200, "application/json", clear
      ? "{\"ok\":true,\"source\":\"AUTOMATIC\"}"
      : "{\"ok\":true,\"source\":\"MANUAL\"}");
}

void CommunicationManager::handlePeerHealth() {
  ++stats_.peerRequests;
  if (!server_.hasArg("node_id") || !server_.hasArg("kind") || !server_.hasArg("ok")) {
    sendApiError(400, "missing_health_field");
    return;
  }
  uint32_t rttMs = 0;
  uint32_t sequence = 0;
  if ((server_.hasArg("rtt_ms") && !parseUint32(server_.arg("rtt_ms"), rttMs)) ||
      (server_.hasArg("sequence") && !parseUint32(server_.arg("sequence"), sequence))) {
    sendApiError(400, "invalid_health_number");
    return;
  }
  const String okText = server_.arg("ok");
  if (okText != "true" && okText != "false" && okText != "1" && okText != "0") {
    sendApiError(400, "invalid_health_boolean");
    return;
  }
  const bool ok = okText == "true" || okText == "1";
  const String error = server_.hasArg("error") ? server_.arg("error") : "";
  const String command = server_.hasArg("command") ? server_.arg("command") : "";
  const String transport = server_.hasArg("transport") ? server_.arg("transport") : "wifi";
  if (!peers_.reportHealth(server_.arg("node_id"), server_.arg("kind"), ok,
                           rttMs, error, command, sequence, transport)) {
    sendApiError(400, "health_report_rejected");
    return;
  }
  if (server_.arg("kind") == "control") noteControlActivity();
  server_.send(200, "application/json", "{\"ok\":true}");
}

void CommunicationManager::handleControlSession() {
  ++stats_.controlSessionRequests;
  if (!server_.hasArg("node_id") || !server_.hasArg("active")) {
    sendApiError(400, "missing_session_field");
    return;
  }
  const int index = peerIndex(server_.arg("node_id"));
  const String active = server_.arg("active");
  if (index < 0 || (active != "1" && active != "0" && active != "true" && active != "false")) {
    sendApiError(400, "invalid_session");
    return;
  }
  if (active == "1" || active == "true") {
    directControlRenewedMs_[index] = millis();
    if (directControlRenewedMs_[index] == 0) directControlRenewedMs_[index] = 1;
    noteControlActivity();
  } else {
    directControlRenewedMs_[index] = 0;
  }
  server_.send(200, "application/json", String("{\"ok\":true,\"active\":") +
               ((active == "1" || active == "true") ? "true" : "false") + "}");
}

void CommunicationManager::noteControlActivity() {
  controlActivityPending_ = true;
  stats_.lastControlActivityMs = millis();
}

bool CommunicationManager::rejectProvisioningDuringControl() {
  if (!coordinatorControlActive()) return false;
  sendApiError(409, "CONTROL_ACTIVE");
  return true;
}

int CommunicationManager::peerIndex(const String& nodeId) const {
  if (nodeId == "PIKU_2_0_1") return 0;
  if (nodeId == "PIKU_2_1_REV_A") return 1;
  return -1;
}

void CommunicationManager::sendPikuResult(const char* command, bool rfAck,
                                          bool rfTransmitted) {
  const PikuControlSnapshot& control = pikuController_.snapshot();
  String body;
  body.reserve(245);
  body = String("{\"ok\":true,\"command\":\"") + command + "\"";
  if (control.lastCommand == static_cast<uint8_t>(RadioCommand::Speed)) {
    body += ",\"percent\":" + String(control.lastValue);
  }
  body += ",\"sequence\":" + String(control.lastSequence);
  body += ",\"rf_transmitted\":" + String(rfTransmitted ? "true" : "false");
  body += ",\"rf_ack\":" + String(rfAck ? "true" : "false");
  body += ",\"controller_lease_active\":" +
          String(pikuController_.controllerLeaseActive() ? "true" : "false");
  body += ",\"controller_lease_ms\":" + String(NodeConfig::PIKU_CONTROLLER_LEASE_MS);
  body += ",\"node_ms\":" + String(millis()) + "}";
  server_.sendHeader("Cache-Control", "no-store");
  server_.send(200, "application/json", body);
}

void CommunicationManager::sendApiError(int status, const String& code) {
  ++stats_.apiErrors;
  server_.send(status, "application/json",
               String("{\"ok\":false,\"error\":\"") + code + "\"}");
}

RadioCommand CommunicationManager::parseMovementCommand(String command) {
  command.trim();
  command.toUpperCase();
  if (command == "FORWARD") return RadioCommand::Forward;
  if (command == "BACKWARD") return RadioCommand::Backward;
  if (command == "LEFT") return RadioCommand::Left;
  if (command == "RIGHT") return RadioCommand::Right;
  return RadioCommand::None;
}

bool CommunicationManager::parseClampedPercent(String value, uint8_t& percent) {
  value.trim();
  if (value.isEmpty()) return false;
  size_t index = 0;
  bool negative = false;
  if (value.charAt(0) == '+' || value.charAt(0) == '-') {
    negative = value.charAt(0) == '-';
    index = 1;
    if (index == value.length()) return false;
  }
  uint16_t magnitude = 0;
  for (; index < value.length(); ++index) {
    const char c = value.charAt(index);
    if (c < '0' || c > '9') return false;
    if (magnitude <= 100) magnitude = static_cast<uint16_t>(magnitude * 10 + (c - '0'));
  }
  percent = negative ? 0 : static_cast<uint8_t>(magnitude > 100 ? 100 : magnitude);
  return true;
}

bool CommunicationManager::parseUint32(String value, uint32_t& parsed) {
  value.trim();
  if (value.isEmpty() || value.length() > 10) return false;
  uint64_t result = 0;
  for (size_t i = 0; i < value.length(); ++i) {
    const char c = value.charAt(i);
    if (c < '0' || c > '9') return false;
    result = result * 10 + static_cast<uint8_t>(c - '0');
    if (result > UINT32_MAX) return false;
  }
  parsed = static_cast<uint32_t>(result);
  return true;
}
