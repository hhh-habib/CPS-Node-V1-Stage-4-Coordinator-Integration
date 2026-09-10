#pragma once

#include <stdint.h>

struct CommunicationStats {
  uint32_t telemetryFramesServed = 0;
  uint32_t pingRequests = 0;
  uint32_t wifiRequests = 0;
  uint32_t pikuControlRequests = 0;
  uint32_t peerRequests = 0;
  uint32_t controlSessionRequests = 0;
  uint32_t httpTimeouts = 0;
  uint32_t parserTimeouts = 0;
  uint32_t lastControlActivityMs = 0;
  uint32_t apiErrors = 0;
};
