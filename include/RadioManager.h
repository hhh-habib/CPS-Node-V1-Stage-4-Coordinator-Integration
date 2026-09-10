#pragma once

#include <RF24.h>
#include "RadioTypes.h"

class RadioManager {
 public:
  RadioManager();
  bool begin();
  void update();
  bool send(const RadioPacket& packet);
  const RadioSnapshot& snapshot() const;
  const char* hardwareStateName() const;
  const char* peerStateName() const;
  const char* heartbeatStateName() const;
  bool peerReachable() const;
  bool heartbeatFresh() const;
  bool successfulAckFresh() const;
  const char* dataRateName() const;
  const char* paLevelName() const;
  const char* lastPacketTypeName() const;
  const char* lastSourceName() const;

 private:
  RF24 radio_;
  RadioSnapshot snapshot_;
  uint32_t lastRxPollMs_ = 0;

  void recordPacketMetadata(const uint8_t* payload, uint8_t length);
};
