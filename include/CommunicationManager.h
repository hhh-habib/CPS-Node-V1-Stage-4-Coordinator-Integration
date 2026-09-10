#pragma once

#include <WebServer.h>
#include "CommunicationTypes.h"
#include "NetworkManager.h"
#include "PikuController.h"
#include "TelemetryManager.h"
#include "WebDashboard.h"

class CommunicationManager {
 public:
  CommunicationManager(NetworkManager& network,
                       TelemetryManager& telemetry,
                       PikuController& pikuController);
  void begin();
  void update();
  const CommunicationStats& stats() const;

 private:
  WebServer server_;
  WebDashboard dashboard_;
  NetworkManager& network_;
  TelemetryManager& telemetry_;
  PikuController& pikuController_;
  CommunicationStats stats_;

  void handleTelemetry();
  void handlePing();
  void handleWifiScan();
  void handleWifiConnect();
  void handleWifiDisconnect(bool forget);
  void handlePikuDrive();
  void handlePikuStop();
  void handlePikuSpeed();
  void sendPikuResult(const char* command, bool rfAck, bool rfTransmitted = true);
  void sendApiError(int status, const String& code);
  static RadioCommand parseMovementCommand(String command);
  static bool parseClampedPercent(String value, uint8_t& percent);
};
