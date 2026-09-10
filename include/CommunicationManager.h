#pragma once

#include "CommunicationTypes.h"
#include "NetworkManager.h"
#include "PeerRegistry.h"
#include "PikuController.h"
#include "PriorityWebServer.h"
#include "TelemetryManager.h"
#include "WebDashboard.h"

class CommunicationManager {
 public:
  CommunicationManager(NetworkManager& network, TelemetryManager& telemetry,
                       PikuController& pikuController, PeerRegistry& peers);
  void begin();
  void update();
  bool consumeControlActivity();
  bool coordinatorControlActive() const;
  const CommunicationStats& stats() const;

 private:
  PriorityWebServer server_;
  WebDashboard dashboard_;
  NetworkManager& network_;
  TelemetryManager& telemetry_;
  PikuController& pikuController_;
  PeerRegistry& peers_;
  CommunicationStats stats_;
  bool controlActivityPending_ = false;
  uint32_t directControlRenewedMs_[2] = {};

  void handleTelemetry();
  void handlePing();
  void handleWifiScan();
  void handleWifiConnect();
  void handleWifiDisconnect(bool forget);
  void handlePikuDrive();
  void handlePikuStop();
  void handlePikuSpeed();
  void handlePeers();
  void handlePeerRegistration();
  void handlePeerOverride(bool clear);
  void handlePeerHealth();
  void handleControlSession();
  void noteControlActivity();
  bool rejectProvisioningDuringControl();
  int peerIndex(const String& nodeId) const;
  void sendPikuResult(const char* command, bool rfAck, bool rfTransmitted = true);
  void sendApiError(int status, const String& code);
  static RadioCommand parseMovementCommand(String command);
  static bool parseClampedPercent(String value, uint8_t& percent);
  static bool parseUint32(String value, uint32_t& parsed);
};
