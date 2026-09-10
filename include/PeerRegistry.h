#pragma once

#include <Arduino.h>
#include <IPAddress.h>

enum class PeerResolutionSource : uint8_t {
  None,
  Registration,
  Mdns,
  Cache,
  Legacy,
  Manual
};

struct PeerRecord {
  const char* nodeId;
  const char* displayName;
  const char* hostname;
  IPAddress legacyIp;
  IPAddress registrationIp;
  IPAddress manualIp;
  IPAddress endpointIp;
  uint16_t port = 80;
  PeerResolutionSource source = PeerResolutionSource::None;
  uint32_t resolvedMs = 0;
  uint32_t registrationMs = 0;
  uint32_t registeredUptimeMs = 0;
  uint32_t telemetryAttemptMs = 0;
  uint32_t telemetrySuccessMs = 0;
  uint32_t controlAttemptMs = 0;
  uint32_t controlSuccessMs = 0;
  uint32_t controlFailureMs = 0;
  uint32_t controlRttMs = 0;
  uint32_t controlSequence = 0;
  uint8_t consecutiveControlFailures = 0;
  bool manualActive = false;
  bool endpointAvailable = false;
  char schemaVersion[16] = {};
  char capabilities[80] = {};
  char telemetryError[40] = {};
  char controlError[40] = {};
  char lastCommand[16] = {};
  char selectedTransport[8] = "wifi";
};

class PeerRegistry {
 public:
  PeerRegistry();
  void update(bool legacyAllowed);
  bool registerPeer(const String& nodeId, const IPAddress& remoteIp,
                    const String& schemaVersion, const String& capabilities,
                    uint32_t uptimeMs);
  bool setManualOverride(const String& nodeId, const String& ipText);
  bool clearManualOverride(const String& nodeId);
  bool reportHealth(const String& nodeId, const String& kind, bool ok,
                    uint32_t rttMs, const String& error,
                    const String& command, uint32_t sequence,
                    const String& transport);
  String buildJson(bool legacyAllowed);
  const PeerRecord* find(const String& nodeId) const;

  static bool validPrivateIpv4(const IPAddress& ip);
  static const char* sourceName(PeerResolutionSource source);

 private:
  static constexpr size_t PEER_COUNT = 2;
  PeerRecord peers_[PEER_COUNT];

  PeerRecord* findMutable(const String& nodeId);
  void resolve(PeerRecord& peer, bool legacyAllowed, uint32_t nowMs);
  static const char* telemetryState(const PeerRecord& peer, uint32_t nowMs);
  static const char* controlState(const PeerRecord& peer, uint32_t nowMs);
  static String ageJson(uint32_t timestampMs, uint32_t nowMs);
  static String jsonString(const char* value);
  static void copyBounded(char* destination, size_t capacity, const String& value);
};
