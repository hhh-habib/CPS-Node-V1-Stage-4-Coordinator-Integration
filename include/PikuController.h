#pragma once

#include <Arduino.h>

#include "RadioManager.h"

struct PikuControlSnapshot {
  bool commandEverSent = false;
  uint8_t lastCommand = static_cast<uint8_t>(RadioCommand::None);
  uint8_t lastValue = 0;
  uint16_t lastSequence = 0;
  uint32_t lastCommandTxMs = 0;
  uint8_t activeMovement = static_cast<uint8_t>(RadioCommand::None);
  bool controllerLeaseExpired = false;
  uint32_t controllerTimeoutCount = 0;
  uint32_t commandTxSuccess = 0;
  uint32_t commandTxFailure = 0;
  bool lastRfAck = false;
};

class PikuController {
 public:
  explicit PikuController(RadioManager& radio);

  void update();
  bool forward();
  bool backward();
  bool left();
  bool right();
  bool stop();
  bool speed(uint8_t percent);

  const PikuControlSnapshot& snapshot() const;
  const char* lastCommandName() const;
  const char* activeMovementName() const;
  const char* controllerLeaseStateName() const;
  bool controllerLeaseActive() const;
  uint32_t controllerLeaseRemainingMs() const;
  bool lastDriveRequestTransmitted() const;

  static bool isMovementCommand(RadioCommand command);
  static const char* commandName(RadioCommand command);

 private:
  RadioManager& radio_;
  PikuControlSnapshot snapshot_;
  uint16_t sequence_ = 0;
  uint32_t controllerLeaseRenewedMs_ = 0;
  uint32_t lastMovementTxMs_ = 0;
  bool lastDriveRequestTransmitted_ = false;

  bool drive(RadioCommand command);
  bool transmit(RadioCommand command, uint8_t value);
  void expireControllerLease();
  uint16_t nextNonzeroSequence();
};
