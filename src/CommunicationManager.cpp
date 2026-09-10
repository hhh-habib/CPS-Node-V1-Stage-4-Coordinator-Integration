#include "CommunicationManager.h"
#include "NodeConfig.h"

CommunicationManager::CommunicationManager(NetworkManager& network,
                                           TelemetryManager& telemetry,
                                           PikuController& pikuController)
    : server_(80),
      network_(network),
      telemetry_(telemetry),
      pikuController_(pikuController) {}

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
  server_.onNotFound([this]() { sendApiError(404, "not_found"); });
  server_.begin();
  Serial.println("[Communication] HTTP telemetry and PIKU control server started");
}

void CommunicationManager::update() { server_.handleClient(); }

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
  server_.sendHeader("Cache-Control", "no-store");
  server_.send(200, "application/json", network_.scanJson());
}

void CommunicationManager::handleWifiConnect() {
  ++stats_.wifiRequests;
  if (!server_.hasArg("ssid")) {
    sendApiError(400, "missing_ssid");
    return;
  }
  const String password = server_.hasArg("password") ? server_.arg("password") : "";
  if (!network_.connectSta(server_.arg("ssid"), password)) {
    sendApiError(400, "invalid_credentials_format");
    return;
  }
  server_.send(202, "application/json", "{\"ok\":true,\"status\":\"CONNECTING\"}");
}

void CommunicationManager::handleWifiDisconnect(bool forget) {
  ++stats_.wifiRequests;
  network_.disconnectSta(forget);
  server_.send(200, "application/json", forget
      ? "{\"ok\":true,\"status\":\"FORGOTTEN\"}"
      : "{\"ok\":true,\"status\":\"DISCONNECTED\"}");
}

void CommunicationManager::handlePikuDrive() {
  ++stats_.pikuControlRequests;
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
  sendPikuResult("STOP", pikuController_.stop());
}

void CommunicationManager::handlePikuSpeed() {
  ++stats_.pikuControlRequests;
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

void CommunicationManager::sendPikuResult(const char* command, bool rfAck, bool rfTransmitted) {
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
  server_.send(status, "application/json", String("{\"ok\":false,\"error\":\"") + code + "\"}");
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
