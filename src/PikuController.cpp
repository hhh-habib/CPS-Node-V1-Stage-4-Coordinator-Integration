#include "PikuController.h"

#include "NodeConfig.h"

PikuController::PikuController(RadioManager& radio) : radio_(radio) {}

void PikuController::update() {
  if (!controllerLeaseActive()) {
    if (snapshot_.activeMovement != static_cast<uint8_t>(RadioCommand::None)) {
      expireControllerLease();
    }
    return;
  }

  const uint32_t nowMs = millis();
  if (nowMs - lastMovementTxMs_ >= NodeConfig::PIKU_MOVEMENT_REFRESH_MS) {
    transmit(static_cast<RadioCommand>(snapshot_.activeMovement), 0);
    lastMovementTxMs_ = millis();
  }
}

bool PikuController::forward() { return drive(RadioCommand::Forward); }
bool PikuController::backward() { return drive(RadioCommand::Backward); }
bool PikuController::left() { return drive(RadioCommand::Left); }
bool PikuController::right() { return drive(RadioCommand::Right); }

bool PikuController::stop() {
  snapshot_.activeMovement = static_cast<uint8_t>(RadioCommand::None);
  snapshot_.controllerLeaseExpired = false;
  controllerLeaseRenewedMs_ = 0;
  lastMovementTxMs_ = 0;
  return transmit(RadioCommand::Stop, 0);
}

bool PikuController::speed(uint8_t percent) {
  const uint8_t clamped = percent > 100 ? 100 : percent;
  if (snapshot_.activeMovement != static_cast<uint8_t>(RadioCommand::None) &&
      !controllerLeaseActive()) {
    expireControllerLease();
  }
  return transmit(RadioCommand::Speed, clamped);
}

const PikuControlSnapshot& PikuController::snapshot() const { return snapshot_; }

const char* PikuController::lastCommandName() const {
  return commandName(static_cast<RadioCommand>(snapshot_.lastCommand));
}

const char* PikuController::activeMovementName() const {
  return commandName(static_cast<RadioCommand>(snapshot_.activeMovement));
}

const char* PikuController::controllerLeaseStateName() const {
  if (controllerLeaseActive()) return "ACTIVE";
  return snapshot_.controllerLeaseExpired ? "EXPIRED" : "INACTIVE";
}

bool PikuController::controllerLeaseActive() const {
  if (snapshot_.activeMovement == static_cast<uint8_t>(RadioCommand::None)) return false;
  return millis() - controllerLeaseRenewedMs_ < NodeConfig::PIKU_CONTROLLER_LEASE_MS;
}

uint32_t PikuController::controllerLeaseRemainingMs() const {
  if (!controllerLeaseActive()) return 0;
  const uint32_t elapsedMs = millis() - controllerLeaseRenewedMs_;
  return NodeConfig::PIKU_CONTROLLER_LEASE_MS - elapsedMs;
}

bool PikuController::lastDriveRequestTransmitted() const {
  return lastDriveRequestTransmitted_;
}

bool PikuController::isMovementCommand(RadioCommand command) {
  return command == RadioCommand::Forward || command == RadioCommand::Backward ||
         command == RadioCommand::Left || command == RadioCommand::Right;
}

const char* PikuController::commandName(RadioCommand command) {
  switch (command) {
    case RadioCommand::Stop: return "STOP";
    case RadioCommand::Forward: return "FORWARD";
    case RadioCommand::Backward: return "BACKWARD";
    case RadioCommand::Left: return "LEFT";
    case RadioCommand::Right: return "RIGHT";
    case RadioCommand::Speed: return "SPEED";
    case RadioCommand::None: return "NONE";
  }
  return "UNKNOWN";
}

bool PikuController::drive(RadioCommand command) {
  if (!isMovementCommand(command)) return false;

  const uint32_t nowMs = millis();
  const bool sameActiveDirection =
      controllerLeaseActive() &&
      snapshot_.activeMovement == static_cast<uint8_t>(command);
  snapshot_.activeMovement = static_cast<uint8_t>(command);
  snapshot_.controllerLeaseExpired = false;
  controllerLeaseRenewedMs_ = nowMs;

  if (sameActiveDirection) {
    lastDriveRequestTransmitted_ = false;
    return snapshot_.lastRfAck;
  }

  lastDriveRequestTransmitted_ = true;
  const bool acknowledged = transmit(command, 0);
  lastMovementTxMs_ = millis();
  return acknowledged;
}

bool PikuController::transmit(RadioCommand command, uint8_t value) {
  RadioPacket packet;
  packet.protocolVersion = NodeConfig::NRF_PROTOCOL_VERSION;
  packet.packetType = static_cast<uint8_t>(RadioPacketType::Command);
  packet.sourceNode = static_cast<uint8_t>(RadioNode::NodeV1);
  packet.flags = 0;
  packet.sequence = command == RadioCommand::Stop ? sequence_ : nextNonzeroSequence();
  packet.payload0 = static_cast<uint8_t>(command);
  packet.payload1 = command == RadioCommand::Speed ? value : 0;
  packet.uptimeMs = millis();

  const bool acknowledged = radio_.send(packet);
  snapshot_.commandEverSent = true;
  snapshot_.lastCommand = static_cast<uint8_t>(command);
  snapshot_.lastValue = packet.payload1;
  snapshot_.lastSequence = packet.sequence;
  snapshot_.lastCommandTxMs = millis();
  snapshot_.lastRfAck = acknowledged;
  if (acknowledged) ++snapshot_.commandTxSuccess;
  else ++snapshot_.commandTxFailure;
  return acknowledged;
}

void PikuController::expireControllerLease() {
  snapshot_.activeMovement = static_cast<uint8_t>(RadioCommand::None);
  snapshot_.controllerLeaseExpired = true;
  controllerLeaseRenewedMs_ = 0;
  lastMovementTxMs_ = 0;
  ++snapshot_.controllerTimeoutCount;
  const bool acknowledged = transmit(RadioCommand::Stop, 0);
  Serial.printf("[PIKU] Controller lease expired; STOP attempted (timeouts=%lu rf_ack=%s)\n",
                static_cast<unsigned long>(snapshot_.controllerTimeoutCount),
                acknowledged ? "YES" : "NO");
}

uint16_t PikuController::nextNonzeroSequence() {
  ++sequence_;
  if (sequence_ == 0) ++sequence_;
  return sequence_;
}
