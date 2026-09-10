#include <Arduino.h>

#include "CommunicationManager.h"
#include "DisplayManager.h"
#include "NetworkManager.h"
#include "NodeConfig.h"
#include "PeerRegistry.h"
#include "PikuController.h"
#include "RadioManager.h"
#include "SafetyManager.h"
#include "SensorManager.h"
#include "TelemetryManager.h"

SensorManager sensors;
RadioManager radio;
PikuController pikuController(radio);
PeerRegistry peers;
SafetyManager safety;
NetworkManager network;
DisplayManager display;
TelemetryManager telemetry(sensors, radio, pikuController, safety, network);
CommunicationManager communication(network, telemetry, pikuController, peers);

namespace {
uint32_t lastSerialLogMs = 0;

void logStatus() {
  const uint32_t nowMs = millis();
  if (nowMs - lastSerialLogMs < NodeConfig::SERIAL_LOG_INTERVAL_MS) return;
  lastSerialLogMs = nowMs;
  const SensorSnapshot& sensor = sensors.snapshot();
  const RadioSnapshot& radioState = radio.snapshot();
  Serial.printf("[Node] seq=%lu temp=%.1fC hum=%.1f%% mq2=%d flame=%s nrf=%s peer=%s rx=%lu alarm=%s heap=%u psram=%u\n",
                static_cast<unsigned long>(telemetry.sequence()), sensor.temperatureC, sensor.humidityPct,
                sensor.gasFiltered, sensor.flameDetected ? "YES" : "NO", radio.hardwareStateName(),
                radio.peerStateName(), static_cast<unsigned long>(radioState.rxPackets),
                safety.causesText().c_str(), ESP.getFreeHeap(), ESP.getFreePsram());
}
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("CPS Node V1");
  Serial.println("ESP32-S3 fixed environmental and dual-wireless firmware");
  Serial.printf("[Memory] Flash=%u bytes, PSRAM=%u bytes\n", ESP.getFlashChipSize(), ESP.getPsramSize());

  sensors.begin();
  safety.begin();
  display.begin();
  radio.begin();
  network.begin();
  telemetry.begin();
  communication.begin();
}

void loop() {
  communication.update();
  bool controlActivity = communication.consumeControlActivity();

  // Lease expiry and active movement refresh remain control-critical even
  // though ordinary nRF receive diagnostics are scheduled as background work.
  pikuController.update();
  sensors.updateFast();
  safety.update(sensors.snapshot());

  communication.update();
  controlActivity = communication.consumeControlActivity() || controlActivity;
  telemetry.update();
  network.update();

  if (!controlActivity) {
    sensors.updateBackground();
    radio.update();
    display.update(sensors.snapshot(), radio, safety, network);
    logStatus();
  }
  yield();
}
