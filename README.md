# CPS Node V1 — Stage 4 Coordinator Integration

CPS Node V1 is the fixed environmental sensing and coordination node of the IUB-IRCPS multi-node cyber-physical robotics platform. This Stage 4 firmware provides the centralized `/cps` command center, Wi-Fi-first communication, robot endpoint and health management, environmental telemetry, SoftAP/STA networking, and secondary nRF24 communication for cooperation with PIKU mobile agents.

This repository is the frozen coordinator-integration snapshot. It preserves the physically observed Node V1 SoftAP/STA baseline and the communication-first firmware used for the final integration milestone. The reported final test establishes a physical pass for Node V1 + PIKU V2.0.1 + PIKU 2.1 operating together on the shared `realme2pro` network, while the firmware remains unchanged.

## Study this repository

- [SOFTWARE_EXPLANATION.md](SOFTWARE_EXPLANATION.md) — beginner-friendly explanation of the coordinator software.
- [SOFTWARE_ALGORITHMS.md](SOFTWARE_ALGORITHMS.md) — source-verified algorithms for sensing, networking, peer management, `/cps`, health monitoring, command safety, and recovery.
- [ARCHITECTURE_DIAGRAM.md](ARCHITECTURE_DIAGRAM.md) — Mermaid diagrams for Node V1 internals, communication-first scheduling, standalone/integrated modes, repository relationships, the three-node platform, and the research roadmap.

In one line: **CPS Node V1 = fixed sensing + coordinator + `/cps` command center; PIKU V2.0.1 = mobile CPS agent; PIKU 2.1 Rev A = advanced mobile CPS agent.** Together they form the reported physically validated IUB-IRCPS distributed three-node CPS platform.

## What this repository is

Node V1 is not another mobile robot. It is the platform's:

- fixed environmental sensing node;
- main CPS coordinator and Wi-Fi communication hub;
- centralized command-center host;
- logical peer, endpoint, telemetry-health, and control-health manager;
- secondary nRF24 endpoint for bounded experimental machine-to-machine control.

The PIKU robots remain mobile agents and retain their own local autonomy, sensing, safety behavior, and direct Wi-Fi control endpoints.

## Research context

The repository records one stage in a distributed Intelligent Robotics and Cyber-Physical Systems research platform:

```text
PIKU 2.1 Rev A — Advanced Firmware
        |
        | validated standalone mobile-robot foundation
        v
PIKU 2.1 Rev A — Stage 4 CPS Integration
        |
        | CPS-connected advanced mobile agent
        +----------------------+
                               |
PIKU 2.0.1 --------------------+
existing mobile CPS agent      |
                               v
                        CPS Node V1
                  fixed sensing + coordinator
                     + central /cps dashboard
                               |
                               v
                    IUB-IRCPS multi-node CPS
```

PIKU 2.1 Advanced Firmware establishes the standalone robot intelligence. Its Stage 4 repository migrates that robot into the CPS architecture. PIKU 2.0.1 supplies the existing mobile CPS-agent baseline. This repository supplies the fixed sensing, coordination, communication management, and system-level command-center role.

## Related repositories

- [CPS Node V1 Stage 4 Coordinator Integration](https://github.com/hhh-habib/CPS-Node-V1-Stage-4-Coordinator-Integration) — this fixed sensing and coordinator repository.
- [PIKU V2.0.1 Stage 3 CPS Integration](https://github.com/hhh-habib/PIKU-V2.0.1-Stage-3-CPS-Integration) — the mobile CPS-agent integration repository used in the three-node platform.
- [PIKU 2.1 Rev A — Advanced Firmware](https://github.com/hhh-habib/PIKU-2.1-Rev-A-Advanced-Firmware) — the validated standalone advanced mobile-robot firmware foundation.
- [PIKU 2.1 Rev A — Stage 4 CPS Integration](https://github.com/hhh-habib/PIKU-2.1-Rev-A-Stage-4-CPS-Integration) — the advanced PIKU mobile agent migrated into the multi-node CPS architecture.
- [PIKU V2.0.1 Advanced Firmware](https://github.com/hhh-habib/PIKU-V2.0.1-Advanced-Firmware) — the existing ESP32 mobile CPS agent and its advanced sensing, control, and autonomy firmware.
- [CPS Node V1 Physical Development](https://github.com/hhh-habib/CPS-Node-V1-Physical-Development) — the physical-development, architecture, and bounded validation record for Node V1.

## System architecture

The main data and control paths are:

```text
phone / laptop browser
        |
        +-- GET Node V1 /cps and /api/telemetry
        |
        +-- direct HTTP telemetry/control --> PIKU 2.0.1
        |
        +-- direct HTTP telemetry/control --> PIKU 2.1 Rev A
        |
        +-- selected same-origin control --> Node V1 --> nRF24 --> PIKU 2.1

Node V1 peer registry: identity + current endpoint + evidence + separate health
```

Wi-Fi/HTTP is the primary transport for the dashboard, robot control, telemetry, peer health, endpoint management, and shared-router or phone-hotspot operation. Node V1's SoftAP is the recovery and legacy integration network. nRF24 is an optional, low-duty secondary path and is not an automatic failover mechanism.

## Hardware platform and pin mapping

The current production target is an ESP32-S3 N16R8 with 16 MB flash and 8 MB OPI PSRAM, a DHT22, an MQ-2 analog module, an active-low flame sensor, an ST7735S 128 × 160 TFT, and an nRF24L01+PA+LNA module on a regulated adapter.

| GPIO | Function |
|---:|---|
| 4 | MQ-2 analog output through the documented divider |
| 5 | DHT22 data |
| 6 | Flame sensor digital output |
| 8 | ST7735S reset |
| 9 | ST7735S D/C |
| 10 | ST7735S chip select |
| 11 | Shared SPI MOSI: TFT + nRF24 |
| 12 | Shared SPI SCK: TFT + nRF24 |
| 13 | Shared SPI MISO: nRF24 |
| 14 | nRF24 CE |
| 15 | nRF24 CSN |
| 16 | Free/reserved after the Stage 4 hardware reformation |

The TFT and nRF24 share the ESP32 hardware SPI bus and use independent chip-select pins. [FINAL_HARDWARE_VALIDATION.md](FINAL_HARDWARE_VALIDATION.md) preserves the earlier integrated physical baseline. The later authorized [nRF24 upgrade record](docs/NODE_V1_NRF24_UPGRADE.md) documents removal of the retired SG90/HC-SR04 production functions and is authoritative for the current Stage 4 pin use. Historical bring-up code remains evidence and is not compiled.

## Firmware architecture

- `NodeConfig` centralizes identity, timing, thresholds, networking, and radio constants.
- `PinConfig` defines the current production GPIO map.
- `SensorManager` schedules DHT22, filtered MQ-2 raw ADC, and flame acquisition.
- `SafetyManager` owns the environmental alarm state.
- `NetworkManager` provides always-on SoftAP, cooperative STA recovery, mDNS, and transactional last-known-good credentials.
- `PriorityWebServer` bounds synchronous HTTP ownership windows.
- `PeerRegistry` tracks two fixed logical robot identities and their endpoint evidence and health.
- `CommunicationManager` owns dashboard/API routes, provisioning, peer operations, and control-session guards.
- `RadioManager` and `PikuController` provide bounded nRF24 diagnostics and lease-protected PIKU 2.1 commands.
- `TelemetryManager`, `WebDashboard`, and `DisplayManager` publish local browser/TFT state.
- `main.cpp` performs cooperative orchestration only.

No motor, drivetrain, navigation, radar, servo, or ultrasonic behavior is implemented in Node V1 production firmware.

## Communication-first scheduling

The verified source order is:

1. bounded HTTP/control service;
2. active movement lease expiry and required STOP/refresh handling;
3. fast MQ-2/flame sensing and safety evaluation;
4. a second bounded HTTP opportunity;
5. telemetry sequencing and critical Wi-Fi maintenance;
6. slower DHT sensing, generic nRF receive, TFT, and serial work only when control was not just serviced;
7. cooperative yield.

The design gives STOP and active movement leases control-critical treatment. `PriorityWebServer` uses bounded parsing/data/close windows; generic background work cannot take ownership of the loop indefinitely. This architecture improves responsiveness without weakening Node V1 environmental sensing or robot-side safety behavior.

## Wi-Fi architecture

### SoftAP recovery network

- SSID: `IUB-IRCPS`
- fixed Node V1 address: `192.168.10.1`
- mode: remains available while STA is disconnected, connecting, or connected
- dashboard: `http://192.168.10.1/`
- command center: `http://192.168.10.1/cps`

The passphrase is held in private configuration and is intentionally not printed here.

### STA, routers, and phone hotspots

Node V1 can join a home network, lab router, or phone hotspot while retaining the SoftAP. The final baseline session observed STA association to the `realme2pro` phone hotspot and simultaneous dashboard access over SoftAP and the DHCP-assigned STA address. DHCP addresses can change and must not be treated as permanent. The active STA address is exposed by the dashboard.

When mDNS starts successfully, `http://node-v1.local/` may be available. Phone and platform mDNS support varies, so the current dashboard-reported IP remains the dependable discovery fallback.

### Last-known-good credentials

Submitted credentials are held as a RAM-only candidate while association is attempted. A candidate replaces the stored last-known-good profile only after three stable connected seconds. Authentication, missing-AP, or 20-second candidate timeout failure discards it and restores the previous working profile. Unexpected link loss uses cooperative 15-second recovery attempts while SoftAP remains available. **Disconnect** retains the stored profile but suspends retries for the boot; only explicit **Forget** removes it.

## `/cps` centralized dashboard

Node V1 hosts the main multi-node command center at `/cps`. It is designed to display and control:

- CPS Node V1;
- PIKU 2.0.1;
- PIKU 2.1 Rev A Stage 4.

Normal robot Wi-Fi movement remains direct browser-to-robot HTTP. Node V1 provides the shared system view and manages logical identity, current endpoints, endpoint evidence, telemetry health, control health, selected transport, and communication diagnostics. PIKU 2.1's nRF path is explicitly operator-selected; endpoint or transport changes cancel any hold, dispatch best-effort STOP on the old frozen path, and require a fresh press.

The dashboard uses embedded HTML, CSS, and JavaScript only. It has no external web assets or cloud runtime dependency.

## Peer registry and health model

The fixed-size registry contains:

- `PIKU_2_0_1`
- `PIKU_2_1_REV_A`

For each peer it can track identity, hostname, current IP, endpoint source, registration evidence, manual override, last activity, selected/available transport, and independent telemetry/control results. Fresh dynamic registration uses the connection's TCP source address and expires after 15 seconds without renewal. RFC1918 manual overrides are RAM-only. Legacy `.21`/`.22` fallback remains available in the appropriate SoftAP context.

Telemetry health is `ONLINE`, `STALE`, or `OFFLINE`. Control health is independently `UNKNOWN`, `REACHABLE`, `DEGRADED`, or `UNREACHABLE`. The split is deliberate: stale telemetry does not prove that a control route is unavailable, and recent control success does not make stale telemetry current.

Node-side dynamic registration is implemented. Periodic robot-side registration, logical-identity compatibility, and dynamic-origin CORS changes remain later integration work unless separately validated.

## Robot communication and nRF24 role

The primary path is 2.4 GHz Wi-Fi/HTTP. PIKU control remains direct where applicable, using each robot's own safety and command contracts.

nRF24 is optional, bounded, secondary, and experimental. Current source uses channel 76, 250 kbps, CRC-16, RF retry delay/count 5/3, generic receive eligibility every 10 ms, and at most four packets per generic pass. Background nRF work is deferred after important HTTP control, while the 250 ms movement refresh, 600 ms Node controller lease, and expiry STOP remain control-critical. A recent valid heartbeat or command ACK can prove RF reachability; heartbeat freshness remains a separate diagnostic.

There is no claim of automatic Wi-Fi/nRF failover, completed RF range characterization, or completed three-node packet exchange.

## Environmental sensing and safety philosophy

- DHT22 supplies temperature and humidity.
- MQ-2 supplies filtered raw ADC values for qualitative/relative gas, smoke, or combustible-risk indication; it does not report calibrated ppm.
- The active-low flame input supplies digital flame indication.
- `SafetyManager` is the single server-side source of environmental alarm truth.

Communication remains responsive during normal sensing, but local fast safety acquisition is retained ahead of background work. Movement leases, explicit STOP, endpoint freezing, newer command sequences, and robot-side fail-safes provide layered control protection. This is a prototype research system, not certified industrial, fire, gas, or life-safety equipment.

## APIs

Important routes include:

| Method | Route | Purpose |
|---|---|---|
| GET | `/api/telemetry` | Node environmental, wireless, health, and system telemetry |
| GET | `/api/ping` | application-layer link check |
| GET | `/api/peers` | compact peer endpoint/evidence/health inventory |
| POST | `/api/peers/register` | known-peer dynamic registration |
| POST | `/api/peers/override` | RAM-only private-IPv4 endpoint override |
| POST | `/api/peers/override/clear` | clear manual endpoint override |
| POST | `/api/peers/health` | bounded dashboard telemetry/control observations |
| POST | `/api/control/session` | direct-control provisioning guard lease |
| GET | `/api/wifi/scan` | asynchronous network scan |
| POST | `/api/wifi/connect` | begin candidate STA association |
| POST | `/api/wifi/disconnect` | disconnect while retaining LKG credentials |
| POST | `/api/wifi/forget` | clear stored STA credentials |
| POST | `/api/piku21/drive` | lease-protected nRF direction request |
| POST | `/api/piku21/stop` | immediate nRF STOP |
| POST | `/api/piku21/speed` | bounded nRF speed request |

See [docs/API.md](docs/API.md) for the response schema and exact contracts, and [docs/COMMUNICATION_ARCHITECTURE.md](docs/COMMUNICATION_ARCHITECTURE.md) for the link model.

## Physical validation

The Stage 4 coordinator baseline records observed successful ESP32-S3 boot, environmental telemetry, embedded dashboards, the `IUB-IRCPS` SoftAP at `192.168.10.1`, STA association to a real phone hotspot, DHCP addressing, simultaneous AP+STA operation, dashboard access through both paths, stable communication during the session, nRF initialization reporting `READY`, and no abnormal reboot/crash observed during that test.

The final three-node integration test subsequently reported **FULL THREE-NODE CPS INTEGRATION — PHYSICAL PASS**: Node V1 and both PIKUs were online; both robots registered; both telemetry feeds were available through `/cps`; both robots were controlled from `/cps`; MANUAL, AUTO, and STOP were tested; independent robot SoftAP/STA access was retained; and no abnormal crash or reboot was observed during the reported session. Responsiveness was qualitatively reported as very good, not instrumented.

See [Stage 4 coordinator physical validation](docs/STAGE4_COORDINATOR_PHYSICAL_VALIDATION.md) for the dated final result, preserved earlier history, and evidence boundaries.

## Current evidence limits

- A long integrated soak has not yet been completed.
- Instrumented latency distributions and formal Wi-Fi/nRF range measurements have not been recorded.
- nRF24 is secondary; no automatic transport failover is implemented.
- MQ-2 output is qualitative raw/filtered ADC evidence, not ppm.
- The prototype is not certified industrial, fire, gas, or life-safety equipment.

## Repository structure

```text
include/                       firmware interfaces, constants, and pin map
src/                           production firmware and embedded dashboards
tools/validate_cps_assets.mjs  static dashboard/API/control invariant validator
docs/                          architecture, API, hardening, and validation records
docs/bringup/                  historical known-good bring-up evidence; not compiled
platformio.ini                 ESP32-S3 PlatformIO environment
FINAL_HARDWARE_VALIDATION.md   preserved earlier physical baseline
SOFTWARE_EXPLANATION.md        beginner-oriented system guide
SOFTWARE_ALGORITHMS.md         source-verified algorithm guide
ARCHITECTURE_DIAGRAM.md        GitHub-renderable architecture and roadmap diagrams
```

Generated `.pio` content, caches, logs, temporary files, editor-local state, and build binaries are excluded. The private configuration needed for the runnable backup remains in the source tree; do not publish or quote its credential values.

## Build instructions

Install PlatformIO, then run:

```powershell
pio run -t clean
pio run
deno run --allow-read tools/validate_cps_assets.mjs
git diff --check
```

The environment preserves the validated 16 MB flash, `default_16MB.csv` partition, and `qio_opi` PSRAM configuration. `COM7` is a workstation-specific upload/monitor setting; adjust only for the target workstation. Building does not flash hardware.

## CPS Research Roadmap

**Past:** PIKU V1 → PIKU V2.0 → PIKU V2.0.1 established the evolving mobile-robot foundation.

**Current evolution:** CPS Node V1 supplies fixed sensing and coordination; PIKU V2.0.1 Stage 3 and PIKU 2.1 Rev A Stage 4 supply the two mobile CPS agents.

**Current milestone:** Node V1 + PIKU V2.0.1 + PIKU 2.1 = a reported, physically validated distributed three-node CPS with centralized human supervision and independent local robot autonomy.

**Planned future research:** localization, mapping, computer vision, TinyML/edge AI, a custom PCB, improved sensing/calibration, autonomous multi-agent missions, instrumented communication studies, ROS 2, and SLAM. These items are planned; they are not implemented by the frozen Stage 4 coordinator firmware.

See the [visual CPS research roadmap](ARCHITECTURE_DIAGRAM.md#diagram-f--cps-research-roadmap).

## Author and research role

**Md Habibur Rahman Habib**<br>
Research Assistant<br>
First Author and Chief Robotics Engineer

CPS Node V1 is part of the Intelligent Robotics and Cyber-Physical Systems research platform.
