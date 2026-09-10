#include "RadioManager.h"

#include <SPI.h>
#include "NodeConfig.h"
#include "PinConfig.h"

namespace {
bool isValidPikuCommand(const RadioPacket& packet) {
  const uint8_t command = packet.payload0;
  if (packet.protocolVersion != NodeConfig::NRF_PROTOCOL_VERSION ||
      packet.packetType != static_cast<uint8_t>(RadioPacketType::Command) ||
      packet.sourceNode != static_cast<uint8_t>(RadioNode::NodeV1) ||
      packet.flags != 0 || command < static_cast<uint8_t>(RadioCommand::Stop) ||
      command > static_cast<uint8_t>(RadioCommand::Speed)) {
    return false;
  }
  if (command != static_cast<uint8_t>(RadioCommand::Stop) && packet.sequence == 0) return false;
  return command == static_cast<uint8_t>(RadioCommand::Speed) ? packet.payload1 <= 100
                                                               : packet.payload1 == 0;
}

bool isFresh(bool everSeen, uint32_t timestampMs) {
  return everSeen && millis() - timestampMs <= NodeConfig::NRF_PEER_STALE_MS;
}
}

RadioManager::RadioManager()
    : radio_(PinConfig::NRF_CE, PinConfig::NRF_CSN, NodeConfig::NRF_SPI_SPEED_HZ) {
  snapshot_.channel = NodeConfig::NRF_CHANNEL;
}

bool RadioManager::begin() {
  snapshot_.initialized = false;
  snapshot_.chipDetected = false;
  snapshot_.listening = false;

  // DisplayManager owns SPI.begin(); this radio joins that initialized bus.
  if (!radio_.begin(&SPI)) {
    Serial.println("[Radio] ERROR: nRF24 not detected; node services will continue");
    Serial.printf("[Radio] Diagnostic: CE=%d CSN=%d SPI=%luHz\n",
                  PinConfig::NRF_CE, PinConfig::NRF_CSN,
                  static_cast<unsigned long>(NodeConfig::NRF_SPI_SPEED_HZ));
    radio_.printPrettyDetails();
    return false;
  }

  snapshot_.chipDetected = radio_.isChipConnected();
  if (!snapshot_.chipDetected) {
    Serial.println("[Radio] ERROR: RF24 begin returned but chip check failed; node services will continue");
    return false;
  }

  radio_.setAddressWidth(5);
  radio_.setChannel(NodeConfig::NRF_CHANNEL);
  radio_.setDataRate(RF24_250KBPS);
  radio_.setPALevel(RF24_PA_LOW);
  radio_.setAutoAck(true);
  radio_.setCRCLength(RF24_CRC_16);
  radio_.setRetries(NodeConfig::NRF_RETRY_DELAY, NodeConfig::NRF_RETRY_COUNT);
  radio_.enableDynamicPayloads();
  radio_.openWritingPipe(NodeConfig::NRF_PIKU_ADDRESS);
  radio_.openReadingPipe(1, NodeConfig::NRF_NODE_ADDRESS);
  radio_.startListening();

  snapshot_.initialized = true;
  snapshot_.listening = true;
  Serial.printf("[Radio] READY: channel=%u rate=%s PA=%s listening=YES\n",
                snapshot_.channel, dataRateName(), paLevelName());
  return true;
}

void RadioManager::update() {
  if (!snapshot_.initialized) return;
  const uint32_t nowMs = millis();
  if (lastRxPollMs_ != 0 &&
      nowMs - lastRxPollMs_ < NodeConfig::NRF_RX_POLL_INTERVAL_MS) return;
  lastRxPollMs_ = nowMs;

  uint8_t pipe = 0;
  uint8_t packetsProcessed = 0;
  while (packetsProcessed < 4 && radio_.available(&pipe)) {
    const uint8_t length = radio_.getDynamicPayloadSize();
    if (length == 0 || length > 32) {
      radio_.flush_rx();
      Serial.printf("[Radio] Dropped invalid payload length: %u\n", length);
      continue;
    }

    uint8_t payload[32] = {};
    radio_.read(payload, length);
    ++packetsProcessed;
    ++snapshot_.rxPackets;
    snapshot_.lastRxMs = millis();
    recordPacketMetadata(payload, length);
  }
}

bool RadioManager::send(const RadioPacket& packet) {
  ++snapshot_.txAttempts;
  snapshot_.lastTxMs = millis();
  if (!snapshot_.initialized) {
    ++snapshot_.txFailure;
    snapshot_.lastTxAck = false;
    return false;
  }

  radio_.stopListening();
  snapshot_.listening = false;
  const bool sent = radio_.write(&packet, sizeof(packet));
  snapshot_.lastTxMs = millis();
  snapshot_.lastTxAck = sent;
  if (sent) {
    ++snapshot_.txSuccess;
    if (isValidPikuCommand(packet)) {
      snapshot_.successfulAckEverSeen = true;
      snapshot_.lastSuccessfulAckMs = snapshot_.lastTxMs;
      snapshot_.peerEverSeen = true;
      snapshot_.lastPeerSeenMs = snapshot_.lastTxMs;
    }
  } else {
    ++snapshot_.txFailure;
  }
  radio_.startListening();
  snapshot_.listening = true;
  return sent;
}

const RadioSnapshot& RadioManager::snapshot() const { return snapshot_; }

const char* RadioManager::hardwareStateName() const {
  return snapshot_.initialized && snapshot_.chipDetected ? "READY" : "ERROR";
}

const char* RadioManager::peerStateName() const {
  return peerReachable() ? "ONLINE" : "OFFLINE";
}

const char* RadioManager::heartbeatStateName() const {
  if (!snapshot_.heartbeatEverSeen) return "UNSEEN";
  return heartbeatFresh() ? "FRESH" : "STALE";
}

bool RadioManager::peerReachable() const {
  return heartbeatFresh() || successfulAckFresh();
}

bool RadioManager::heartbeatFresh() const {
  return isFresh(snapshot_.heartbeatEverSeen, snapshot_.lastHeartbeatMs);
}

bool RadioManager::successfulAckFresh() const {
  return isFresh(snapshot_.successfulAckEverSeen, snapshot_.lastSuccessfulAckMs);
}

const char* RadioManager::dataRateName() const { return "250KBPS"; }
const char* RadioManager::paLevelName() const { return "LOW"; }

const char* RadioManager::lastPacketTypeName() const {
  switch (static_cast<RadioPacketType>(snapshot_.lastPacketType)) {
    case RadioPacketType::Heartbeat: return "HEARTBEAT";
    case RadioPacketType::Status: return "STATUS";
    case RadioPacketType::Command: return "COMMAND";
    case RadioPacketType::Acknowledgement: return "ACK";
    default: return "UNKNOWN";
  }
}

const char* RadioManager::lastSourceName() const {
  switch (static_cast<RadioNode>(snapshot_.lastSourceNode)) {
    case RadioNode::NodeV1: return "NODE-V1";
    case RadioNode::Piku21RevA: return "PIKU-2.1-REV-A";
    default: return "UNKNOWN";
  }
}

void RadioManager::recordPacketMetadata(const uint8_t* payload, uint8_t length) {
  if (length < 3 || payload[0] != NodeConfig::NRF_PROTOCOL_VERSION) return;
  snapshot_.lastPacketType = payload[1];
  snapshot_.lastSourceNode = payload[2];
  if (length == sizeof(RadioPacket) &&
      payload[1] == static_cast<uint8_t>(RadioPacketType::Heartbeat) &&
      payload[2] == static_cast<uint8_t>(RadioNode::Piku21RevA)) {
    snapshot_.heartbeatEverSeen = true;
    snapshot_.lastHeartbeatMs = snapshot_.lastRxMs;
    snapshot_.peerEverSeen = true;
    snapshot_.lastPeerSeenMs = snapshot_.lastRxMs;
  }
}
