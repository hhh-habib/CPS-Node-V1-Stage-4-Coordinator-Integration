#include "PeerRegistry.h"

#include <cstring>

#include "NodeConfig.h"

PeerRegistry::PeerRegistry() {
  peers_[0].nodeId = "PIKU_2_0_1";
  peers_[0].displayName = "PIKU 2.0.1";
  peers_[0].hostname = "piku.local";
  peers_[0].legacyIp = IPAddress(192, 168, 10, 21);

  peers_[1].nodeId = "PIKU_2_1_REV_A";
  peers_[1].displayName = "PIKU 2.1 Rev A";
  peers_[1].hostname = "piku21.local";
  peers_[1].legacyIp = IPAddress(192, 168, 10, 22);
}

void PeerRegistry::update(bool legacyAllowed) {
  const uint32_t nowMs = millis();
  for (size_t i = 0; i < PEER_COUNT; ++i) resolve(peers_[i], legacyAllowed, nowMs);
}

bool PeerRegistry::registerPeer(const String& nodeId, const IPAddress& remoteIp,
                                const String& schemaVersion,
                                const String& capabilities, uint32_t uptimeMs) {
  PeerRecord* peer = findMutable(nodeId);
  if (!peer || !validPrivateIpv4(remoteIp) || schemaVersion.length() > 15 ||
      capabilities.length() > 79) return false;
  peer->registrationIp = remoteIp;
  peer->registrationMs = millis();
  peer->registeredUptimeMs = uptimeMs;
  copyBounded(peer->schemaVersion, sizeof(peer->schemaVersion), schemaVersion);
  copyBounded(peer->capabilities, sizeof(peer->capabilities), capabilities);
  return true;
}

bool PeerRegistry::setManualOverride(const String& nodeId, const String& ipText) {
  PeerRecord* peer = findMutable(nodeId);
  IPAddress ip;
  if (!peer || ipText.length() > 15 || !ip.fromString(ipText) ||
      !validPrivateIpv4(ip)) return false;
  peer->manualIp = ip;
  peer->manualActive = true;
  resolve(*peer, false, millis());
  return true;
}

bool PeerRegistry::clearManualOverride(const String& nodeId) {
  PeerRecord* peer = findMutable(nodeId);
  if (!peer) return false;
  peer->manualActive = false;
  peer->manualIp = IPAddress();
  return true;
}

bool PeerRegistry::reportHealth(const String& nodeId, const String& kind, bool ok,
                                uint32_t rttMs, const String& error,
                                const String& command, uint32_t sequence,
                                const String& transport) {
  PeerRecord* peer = findMutable(nodeId);
  if (!peer || error.length() > 39 || command.length() > 15 ||
      (transport != "wifi" && transport != "nrf")) return false;
  const uint32_t nowMs = millis();
  if (kind == "telemetry") {
    peer->telemetryAttemptMs = nowMs;
    if (ok) {
      peer->telemetrySuccessMs = nowMs;
      peer->telemetryError[0] = '\0';
    } else {
      copyBounded(peer->telemetryError, sizeof(peer->telemetryError), error);
    }
    return true;
  }
  if (kind != "control") return false;
  peer->controlAttemptMs = nowMs;
  peer->controlRttMs = rttMs > 60000 ? 60000 : rttMs;
  peer->controlSequence = sequence;
  copyBounded(peer->lastCommand, sizeof(peer->lastCommand), command);
  copyBounded(peer->selectedTransport, sizeof(peer->selectedTransport), transport);
  if (ok) {
    peer->controlSuccessMs = nowMs;
    peer->consecutiveControlFailures = 0;
    peer->controlError[0] = '\0';
  } else {
    peer->controlFailureMs = nowMs;
    if (peer->consecutiveControlFailures < 255) ++peer->consecutiveControlFailures;
    copyBounded(peer->controlError, sizeof(peer->controlError), error);
  }
  return true;
}

String PeerRegistry::buildJson(bool legacyAllowed) {
  update(legacyAllowed);
  const uint32_t nowMs = millis();
  String json;
  json.reserve(2100);
  json = "{\"ok\":true,\"node_ms\":" + String(nowMs) +
         ",\"resolver\":{\"mdns\":\"DISABLED_BOUNDEDNESS\",\"cache\":\"DISABLED_IDENTITY_VALIDATION\"},\"peers\":[";
  for (size_t i = 0; i < PEER_COUNT; ++i) {
    const PeerRecord& peer = peers_[i];
    if (i) json += ',';
    json += "{\"node_id\":" + jsonString(peer.nodeId);
    json += ",\"display_name\":" + jsonString(peer.displayName);
    json += ",\"hostname\":" + jsonString(peer.hostname);
    json += ",\"schema_version\":" + jsonString(peer.schemaVersion);
    json += ",\"capabilities\":" + jsonString(peer.capabilities);
    json += ",\"registered_uptime_ms\":" +
            (peer.registrationMs ? String(peer.registeredUptimeMs) : String("null"));
    json += ",\"ip\":" + jsonString(peer.endpointAvailable ? peer.endpointIp.toString().c_str() : "");
    json += ",\"port\":" + String(peer.port);
    json += ",\"base_url\":" +
            jsonString(peer.endpointAvailable ? (String("http://") + peer.endpointIp.toString()).c_str() : "");
    json += ",\"resolution_source\":" + jsonString(sourceName(peer.source));
    json += ",\"endpoint_age_ms\":" + ageJson(peer.resolvedMs, nowMs);
    json += ",\"available\":" + String(peer.endpointAvailable ? "true" : "false");
    json += ",\"legacy_ip\":" + jsonString(peer.legacyIp.toString().c_str());
    json += ",\"manual_override\":" + String(peer.manualActive ? "true" : "false");
    json += ",\"evidence\":{\"registration\":" +
            String(peer.registrationMs ? "true" : "false");
    json += ",\"registration_fresh\":" +
            String(peer.registrationMs && nowMs - peer.registrationMs <= NodeConfig::PEER_REGISTRATION_FRESH_MS ? "true" : "false");
    json += ",\"mdns\":false,\"cache_validated\":false,\"legacy\":" +
            String(legacyAllowed ? "true" : "false") + "}";
    json += ",\"telemetry\":{\"state\":" + jsonString(telemetryState(peer, nowMs));
    json += ",\"last_attempt_age_ms\":" + ageJson(peer.telemetryAttemptMs, nowMs);
    json += ",\"last_success_age_ms\":" + ageJson(peer.telemetrySuccessMs, nowMs);
    json += ",\"last_error\":" + jsonString(peer.telemetryError) + "}";
    json += ",\"control\":{\"state\":" + jsonString(controlState(peer, nowMs));
    json += ",\"last_attempt_age_ms\":" + ageJson(peer.controlAttemptMs, nowMs);
    json += ",\"last_success_age_ms\":" + ageJson(peer.controlSuccessMs, nowMs);
    json += ",\"last_failure_age_ms\":" + ageJson(peer.controlFailureMs, nowMs);
    json += ",\"rtt_ms\":" + (peer.controlAttemptMs ? String(peer.controlRttMs) : String("null"));
    json += ",\"last_command\":" + jsonString(peer.lastCommand);
    json += ",\"sequence\":" + String(peer.controlSequence);
    json += ",\"last_error\":" + jsonString(peer.controlError) + "}";
    json += ",\"selected_transport\":" + jsonString(peer.selectedTransport);
    json += ",\"available_transports\":[\"wifi\"";
    if (strcmp(peer.nodeId, "PIKU_2_1_REV_A") == 0) json += ",\"nrf\"";
    json += "]}";
  }
  json += "]}";
  return json;
}

const PeerRecord* PeerRegistry::find(const String& nodeId) const {
  for (size_t i = 0; i < PEER_COUNT; ++i) {
    if (nodeId == peers_[i].nodeId) return &peers_[i];
  }
  return nullptr;
}

bool PeerRegistry::validPrivateIpv4(const IPAddress& ip) {
  if (ip[0] == 10) return true;
  if (ip[0] == 172 && ip[1] >= 16 && ip[1] <= 31) return true;
  return ip[0] == 192 && ip[1] == 168;
}

const char* PeerRegistry::sourceName(PeerResolutionSource source) {
  switch (source) {
    case PeerResolutionSource::Registration: return "REGISTRATION";
    case PeerResolutionSource::Mdns: return "MDNS";
    case PeerResolutionSource::Cache: return "CACHE";
    case PeerResolutionSource::Legacy: return "LEGACY";
    case PeerResolutionSource::Manual: return "MANUAL";
    default: return "NONE";
  }
}

PeerRecord* PeerRegistry::findMutable(const String& nodeId) {
  for (size_t i = 0; i < PEER_COUNT; ++i) {
    if (nodeId == peers_[i].nodeId) return &peers_[i];
  }
  return nullptr;
}

void PeerRegistry::resolve(PeerRecord& peer, bool legacyAllowed, uint32_t nowMs) {
  IPAddress next;
  PeerResolutionSource nextSource = PeerResolutionSource::None;
  if (peer.manualActive) {
    next = peer.manualIp;
    nextSource = PeerResolutionSource::Manual;
  } else if (peer.registrationMs &&
             nowMs - peer.registrationMs <= NodeConfig::PEER_REGISTRATION_FRESH_MS) {
    next = peer.registrationIp;
    nextSource = PeerResolutionSource::Registration;
  } else if (legacyAllowed) {
    next = peer.legacyIp;
    nextSource = PeerResolutionSource::Legacy;
  }
  const bool available = nextSource != PeerResolutionSource::None;
  if (peer.source != nextSource || peer.endpointAvailable != available ||
      (available && peer.endpointIp != next)) {
    peer.endpointIp = next;
    peer.source = nextSource;
    peer.endpointAvailable = available;
    peer.resolvedMs = nowMs;
  }
}

const char* PeerRegistry::telemetryState(const PeerRecord& peer, uint32_t nowMs) {
  if (!peer.telemetrySuccessMs) return "OFFLINE";
  const uint32_t ageMs = nowMs - peer.telemetrySuccessMs;
  if (ageMs <= NodeConfig::PEER_TELEMETRY_ONLINE_MS) return "ONLINE";
  return ageMs <= NodeConfig::PEER_TELEMETRY_OFFLINE_MS ? "STALE" : "OFFLINE";
}

const char* PeerRegistry::controlState(const PeerRecord& peer, uint32_t nowMs) {
  if (!peer.controlAttemptMs) return "UNKNOWN";
  if (peer.controlSuccessMs &&
      nowMs - peer.controlSuccessMs <= NodeConfig::PEER_CONTROL_REACHABLE_MS) {
    return peer.controlFailureMs > peer.controlSuccessMs ? "DEGRADED" : "REACHABLE";
  }
  return peer.consecutiveControlFailures >= 3 ? "UNREACHABLE" : "DEGRADED";
}

String PeerRegistry::ageJson(uint32_t timestampMs, uint32_t nowMs) {
  return timestampMs ? String(nowMs - timestampMs) : "null";
}

String PeerRegistry::jsonString(const char* value) {
  String result = "\"";
  if (value) {
    for (size_t i = 0; value[i] != '\0'; ++i) {
      const char c = value[i];
      if (c == '\"' || c == '\\') result += '\\';
      if (static_cast<uint8_t>(c) >= 0x20) result += c;
    }
  }
  result += '\"';
  return result;
}

void PeerRegistry::copyBounded(char* destination, size_t capacity,
                               const String& value) {
  if (!capacity) return;
  const size_t length = min(value.length(), capacity - 1);
  memcpy(destination, value.c_str(), length);
  destination[length] = '\0';
}
