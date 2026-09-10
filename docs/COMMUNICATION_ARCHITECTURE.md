# Communication Architecture

## System role

CPS Node V1 is a fixed environmental sensing and safety endpoint with two independent local wireless paths:

```text
DHT22 | MQ-2 | Flame
          |
          v
SensorManager -> SafetyManager -> TelemetryManager
          |                           |
          v                           v
ST7735S local UI              Embedded HTTP/JSON server
          |                           |
          +----------- ESP32-S3 ------+
                         |
                  Wi-Fi AP + STA
                         |
                  Browser dashboard

PIKU 2.1 Rev A <-> nRF24L01+PA+LNA <-> RadioManager <-> PikuController
                                                               |
                                              same-origin HTTP control API
```

The nRF24 subsystem listens except for bounded command writes. Each initialized write calls `stopListening()`, performs the RF24 write, and immediately calls `startListening()`. There is no periodic placeholder traffic. RF peer reachability is current when either a valid PIKU heartbeat or a successful valid-command RF ACK is within the common 5000 ms peer window. Heartbeat age/freshness remains separately observable and can be stale while command ACKs keep the peer reachable.

## Shared SPI ownership

The ST7735S and nRF24 share one ESP32 hardware SPI object:

| Signal | GPIO | Consumers |
|---|---:|---|
| MOSI | 11 | TFT and nRF24 |
| SCK | 12 | TFT and nRF24 |
| MISO | 13 | nRF24 |
| TFT CS | 10 | TFT |
| nRF CE | 14 | nRF24 |
| nRF CSN | 15 | nRF24 |

`DisplayManager::begin()` is the sole owner of `SPI.begin()`. It initializes SCK/MISO/MOSI before `RadioManager::begin()`. RF24 begins on that same `SPI` object and does not create a competing bus-initialization path.

## Runtime data ownership

- `SensorManager` owns environmental samples and validity/freshness timestamps.
- `SafetyManager` alone converts environmental sensor truth into alarm causes.
- `NetworkManager` owns the saved last-known-good profile, RAM-only candidate, AP/STA connection state, and rollback/reconnect policy.
- `PeerRegistry` owns the fixed two-peer identity table, selected endpoints/evidence, and separate telemetry/control health.
- `RadioManager` owns RF24 hardware configuration, receive polling, bounded half-duplex transmit, counters, ACK-aware peer reachability, heartbeat-only freshness, and last-packet metadata.
- `PikuController` owns command construction, command sequence allocation, first/change immediate TX, same-direction lease-only renewal, active movement refresh, controller lease expiry, timeout STOP, and command diagnostics.
- `TelemetryManager` produces the sequenced JSON representation.
- `CommunicationManager` owns `PriorityWebServer`, HTTP activity/timeout counters, peer/session APIs, guarded Wi-Fi provisioning, and PIKU control routes.
- Browser JavaScript renders node truth and never duplicates alarm thresholds.

## Failure isolation

A failed RF24 `begin()` performs one diagnostic report and returns. There is no infinite retry, fatal loop or multi-second delay. Environmental acquisition, alarm evaluation, TFT presentation, AP+STA recovery, telemetry and HTTP remain active. Radio status never enters the environmental alarm mask.

## nRF24 baseline

| Setting | Value |
|---|---|
| Channel | 76 |
| SPI clock | 4 MHz |
| Data rate | 250 kbps |
| PA level | LOW |
| Auto acknowledgement | Enabled |
| CRC | 16 bit |
| Retry delay/count | 5 / 3 |
| Node receive address | `NV101` (5 bytes) |
| PIKU address | `P21RA` (5 bytes) |

The 12-byte versioned `RadioPacket` uses fixed-width fields with compile-time size and offset checks. Command packets use type 3, source 1, flags 0, a little-endian `uint16_t` sequence at bytes 4-5, opcode at byte 6, SPEED value at byte 7, and little-endian Node uptime at bytes 8-11.

Every non-STOP TX, including movement refresh and SPEED, receives a new nonzero sequence. Increment skips zero after `uint16_t` rollover. STOP does not advance the counter and carries the current sequence; zero is permitted only when STOP is sent before any non-STOP command.

## HTTP and Wi-Fi topology

The ESP32 remains in `WIFI_AP_STA`. A failed candidate association does not remove the local SoftAP or overwrite NVS. Candidates are saved only after a three-second stable connection; failure restores the previous last-known-good profile. The separate `/cps` browser application obtains robot endpoints from `/api/peers` but keeps normal Wi-Fi telemetry/control browser-to-robot. Legacy `.21/.22` endpoints remain available in AP-only operation. Each movement hold freezes its endpoint and, for PIKU 2.1, transport. No active movement is transferred automatically between paths.

`PriorityWebServer` retains Arduino `WebServer` routing while limiting initial/request ownership to 250 ms, POST/send to 1000 ms, and close to 250 ms. The cooperative loop calls it first and again after the active lease and fast safety inputs. Control activity suppresses only background DHT, generic RF RX, display, and serial work for that pass.

## Timing

| Activity | Nominal timing |
|---|---:|
| `/cps` normal telemetry polling | 1000 ms per source, phases 0/300/600 ms |
| `/cps` movement telemetry polling | 1500 ms per source |
| `/cps` per-source request timeout | 1800 ms, independent short-lived controllers |
| `/cps` PIKU 2.0.1 hold renewal | 250 ms, direct sequenced Wi-Fi command |
| `/cps` PIKU 2.1 Wi-Fi hold renewal | 250 ms, direct sequenced Wi-Fi command |
| `/cps` PIKU 2.1 nRF lease renewal | 200 ms, same-direction Node request |
| Node telemetry sequence update | 250 ms (4 Hz) |
| Fast environmental inputs | 100 ms |
| DHT22 read | 2500 ms |
| TFT update eligibility | 400 ms |
| Radio receive polling | 10 ms eligibility, maximum four packets/pass |
| PIKU held-movement refresh | 250 ms |
| Node controller lease | 600 ms |

All schedules use rollover-safe unsigned elapsed-time comparisons. Lease expiry is evaluated before refresh: it clears active movement, records a timeout, transmits STOP, and prevents further movement refresh. Explicit STOP likewise clears movement/lease state before its immediate TX. SPEED never creates or renews the movement lease. No FreeRTOS tasks, mesh layer, MQTT, or continuous Node radio heartbeat was added.

The browser renews a held direction every 200 ms. The first valid direction and every direction change transmit immediately and reset the 250 ms movement-refresh schedule. A repeated request for the same currently active direction renews only the 600 ms controller lease; it does not transmit, allocate a sequence, reset `lastMovementTxMs_`, or increment RF TX counters. The controller scheduler therefore remains the sole source of repeated movement RF packets.
