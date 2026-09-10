# CPS Node V1 Software Development

**ESP32-S3 Firmware, Environmental Safety, Wi-Fi + nRF24 Communication, and Browser Telemetry**

This private repository contains the production PlatformIO/Arduino firmware and software-engineering documentation for CPS Node V1. It covers ESP32-S3 environmental acquisition, centralized safety state, AP+STA networking, nRF24 communication readiness, HTTP/JSON telemetry, the embedded browser dashboard, TFT presentation, and supporting architecture documentation.

Firmware 1.3.0 retains the fixed environmental CPS sensing, safety, and dual-wireless endpoint while hardening Node V1 as the communication-first Stage 4 coordinator. HTTP is serviced before background sensing/display work through bounded `PriorityWebServer` ownership windows; Wi-Fi candidates are promoted to last-known-good only after stable association; nRF24 remains a low-duty secondary transport; and a two-peer registry now feeds dynamic, movement-safe `/cps` endpoints.

The firmware reports application-layer sequence, freshness, HTTP service/error counts, Wi-Fi RSSI/channel and AP/STA state, plus explicit nRF24 hardware/listener/counter/peer state. It does not claim Wi-Fi BER/SNR or verified nRF24 peer exchange before a second radio is tested.

The prior integrated hardware baseline is [FINAL_HARDWARE_VALIDATION.md](FINAL_HARDWARE_VALIDATION.md). The authorized September 8 hardware change and current production pin map are recorded in [docs/NODE_V1_NRF24_UPGRADE.md](docs/NODE_V1_NRF24_UPGRADE.md); historical bring-up evidence remains unchanged.

## Companion Physical Development Repository

The public [CPS Node V1 Physical Development repository](https://github.com/hhh-habib/CPS-Node-V1-Physical-Development) contains the prototype photographs, circuit and power documentation, communication and system diagrams, dashboard evidence, bill of materials and cost, and functional validation evidence. This software repository links to that physical record rather than duplicating it.

## Hardware

- ESP32-S3 N16R8: 16 MB flash, 8 MB OPI PSRAM, dual-core 240 MHz, Wi-Fi/BLE
- DHT22 temperature/humidity sensor
- MQ-2 analog gas/smoke sensor (raw ADC only; no ppm claim)
- Active-low digital flame sensor
- nRF24L01+PA+LNA SMA transceiver on a regulated breakout adapter
- ST7735S 128x160 TFT, `INITR_BLACKTAB`, rotation 3

### GPIO summary

| GPIO | Function |
|---:|---|
| 4 | MQ-2 analog output through divider |
| 5 | DHT22 data |
| 6 | Flame sensor digital output |
| 8 | ST7735S reset |
| 9 | ST7735S D/C |
| 10 | ST7735S chip select |
| 11 | Shared SPI MOSI: ST7735S + nRF24 |
| 12 | Shared SPI SCK: ST7735S + nRF24 |
| 13 | Shared SPI MISO: nRF24 |
| 14 | nRF24 CE |
| 15 | nRF24 CSN |
| 16 | Free / reserved |

GPIO 1/2, 7, 16-21, 35-37, and other expansion pins remain free or reserved as documented.

## Firmware architecture

- `NodeConfig`: node identity, timing, calibration, safety thresholds, and Wi-Fi constants.
- `PinConfig`: the current ESP32-S3 GPIO map.
- `SensorManager`: scheduled DHT22, filtered MQ-2 raw ADC, flame acquisition, validity, and freshness.
- `RadioManager`: fail-safe RF24 initialization on the display-owned SPI bus, bounded receive polling, half-duplex transmit, counters, health, ACK-aware peer reachability, and independent heartbeat freshness.
- `PikuController`: protocol-compatible movement/SPEED packet construction, nonzero sequence allocation, immediate direction changes, lease-only same-direction renewal, 250 ms movement refresh, 600 ms controller lease, timeout STOP, and command diagnostics.
- `SafetyManager`: single source of truth for flame, high-gas, and high-temperature alarms.
- `NetworkManager`: transactional last-known-good NVS credentials, always-on Soft AP, non-blocking STA recovery, scanning, RSSI/channel, mDNS, and legacy-subnet overlap detection.
- `PeerRegistry`: bounded identity, endpoint evidence, telemetry/control health, registration, legacy fallback, and explicit manual recovery for the two robot peers.
- `TelemetryManager`: sequenced compact JSON telemetry and freshness/system/link fields.
- `CommunicationManager`: bounded priority HTTP service, peer APIs, control-session guard, Wi-Fi provisioning, and same-origin PIKU control APIs with timeout/activity diagnostics.
- `WebDashboard` / dashboard assets: the existing self-contained telemetry/provisioning UI plus a separate mobile-first `/cps` command center.
- `DisplayManager`: local ST7735S UI with cached partial redraws and alarm override.
- `main.cpp`: cooperative scheduling and module orchestration only.

No motor, drivetrain, navigation, radar, ultrasonic, servo, obstacle-avoidance, or robot movement logic remains.

## Scheduling and responsiveness

The main loop remains cooperative and has no multi-second application delay. It services HTTP first, then the active movement lease/refresh and fast safety inputs, offers HTTP a second time, and only then runs state/network/background work. A pass that serviced control skips DHT, generic nRF receive, TFT, and serial work. Generic nRF receive is eligible every 10 ms and remains bounded to four payloads. Active nRF lease expiry/refresh is never deferred. DHT22 reads remain at 2.5 s, fast environmental inputs at 100 ms, telemetry sequencing at 250 ms, and TFT eligibility at 400 ms.

## Networking workflow

1. Power the node.
2. Connect a phone/laptop to the configured `IUB-IRCPS` SoftAP.
3. Open `http://192.168.10.1/` for the existing dashboard or `http://192.168.10.1/cps` for the integrated command center.
4. On **System**, scan networks, select/enter the home SSID and password, then connect.
5. A candidate stays in RAM while association is attempted. It replaces the stored last-known-good profile only after three stable connected seconds; failure restores the prior profile. Credentials are never returned to the browser.
6. Soft AP remains active in `WIFI_AP_STA` mode while STA is connecting or connected.
7. Use `http://<STA-IP>/` or, when mDNS starts successfully, `http://node-v1.local/`.

**Disconnect** stops STA auto-reconnect until a new connect request or reboot. **Forget** also removes the saved credentials. Unexpected link loss triggers periodic STA recovery while the recovery AP remains available.

Wi-Fi scan/connect/disconnect/forget and peer endpoint overrides return `CONTROL_ACTIVE` while a Node nRF lease or dashboard-reported direct movement session is active. This prevents provisioning changes during motion. A detected STA overlap with the legacy `192.168.10.0/24` SoftAP network is exposed as a warning; use a different external router/hotspot subnet.

## Dashboard

- **Overview**: concise environment, nRF24 hardware/peer state, alarm, uptime, RSSI, sequence, and dual-wireless path summary.
- **PIKU 2.1 RF control**: a mobile-first directional hold pad, prominent STOP, throttled 0-100 speed control, and compact peer/heartbeat/command/ACK/movement/lease/TX telemetry on Overview.
- **Environment**: validity/freshness, thresholds, MQ-2 raw/filtered values, temperature, humidity, and flame.
- **Communication**: AP/STA details and nRF24 hardware, listener, configuration, counters, peer state, and last-packet metadata.
- **System**: node memory/build data, AP/STA details, Wi-Fi provisioning, copyable addresses, application-layer metrics, and a 10-sample ping link test.

The sticky red alarm banner is driven only by server-provided `SafetyManager` state. Browser sound uses Web Audio, requires user activation, and can be muted without hiding visual warnings.

Stage 4C adds the quick RF test panel, and Stage 4D removes redundant held-direction TX while separating peer reachability from heartbeat freshness. Those frozen foundations are documented in the [Stage 4B sender baseline](docs/STAGE4B_NRF24_REMOTE_CONTROL_SENDER.md) and [Stage 4D cleanup](docs/STAGE4D_RF_CONTROL_LATENCY_PEER_STATUS.md).

The final integrated demo view is available at `http://192.168.10.1/cps`. It reads Node V1 locally, refreshes `/api/peers`, and polls each robot directly at the selected registry endpoint. A movement hold freezes endpoint and transport; any change cancels the hold, dispatches STOP on the old path best-effort, and requires a fresh press. Legacy `.21/.22` operation remains the default AP-only fallback, and bounded private-IPv4 manual overrides support recovery. The original `/` dashboard remains registered to its original assets. See [communication-first hardening](docs/NODE_V1_COMMUNICATION_FIRST_HARDENING.md).

## Alarm thresholds

Centralized defaults in `NodeConfig.h`:

- High gas: filtered MQ-2 raw ADC >= 2500 for 1.5 s; clear <= 2300 for 0.5 s. Disabled during the initial 60 s MQ-2 warm-up.
- High temperature: valid DHT22 value >= 50.0 C for 1.0 s; clear <= 47.0 C for 0.5 s.
- Flame: active-low digital detection for 0.1 s; clear for 0.5 s.

These are engineering defaults, not calibrated environmental certification limits. Characterize the installed MQ-2 and environment before safety-critical use.

## TFT anti-flicker strategy

The normal frame is drawn once. Numeric/status regions are cleared with small `fillRect()` calls only when their cached text changes. A full-screen draw occurs only at boot, on entry to an alarm screen, or once when returning from alarm to the normal frame. The display does not call `fillScreen()` on every refresh.

## Build

Requirements: PlatformIO and the libraries listed in `platformio.ini`.

The configured `upload_port` and `monitor_port` are `COM7`, which is specific to the current developer machine. Adjust those port values when building or uploading from another machine; do not change the validated flash, partition, or PSRAM configuration.

```powershell
pio run -t clean
pio run
```

The environment preserves:

```ini
board_upload.flash_size = 16MB
board_build.flash_size = 16MB
board_build.partitions = default_16MB.csv
board_build.arduino.memory_type = qio_opi
build_flags =
    -DBOARD_HAS_PSRAM
```

Upload only after reviewing the build and hardware. The preserved known-good baseline is at `docs/bringup/FINAL_INTEGRATED_HARDWARE_TEST.cpp`; it is documentation and is not compiled.

See [docs/COMMUNICATION_ARCHITECTURE.md](docs/COMMUNICATION_ARCHITECTURE.md) and [docs/API.md](docs/API.md) for the detailed link model and API contract.

## Project Developer

**Md. Habibur Rahman Habib**<br>
**Undergraduate Student & Research Assistant**<br>
Department of Electrical and Electronic Engineering<br>
School of Engineering, Technology and Sciences<br>
Independent University, Bangladesh<br>
Dhaka, Bangladesh

**Project Developer — CPS Node V1**
