# CPS Node V1 Software Explanation

## What is CPS Node V1?

CPS Node V1 is a fixed electronic node in the IUB-IRCPS research platform. Unlike PIKU 2.0.1 and PIKU 2.1, it does not drive around. It stays in one place, observes the environment, provides a local display and web interface, and helps a browser find and supervise the mobile robots.

The Stage 4 version is also the system coordinator. It hosts the main `/cps` page and keeps the small peer registry used by the multi-node dashboard.

## Why do we need it?

A multi-robot system needs a stable place for shared information. The robots must still react locally and safely even if the network disappears, but an operator also needs one screen that shows the fixed node and both robots. Node V1 supplies that shared view without taking local autonomy away from either robot.

## What does fixed sensing mean?

Fixed sensing means Node V1 measures the environment from one stationary position. Its DHT22 reports temperature and humidity. Its MQ-2 provides raw and filtered ADC values that can show a relative gas/smoke/combustible-risk change. Its flame module supplies a digital flame signal.

The MQ-2 result is not calibrated ppm. The complete device is a research prototype, not certified safety equipment.

## What does coordinator mean?

The coordinator helps organize communication. Node V1 knows the logical identities `PIKU_2_0_1` and `PIKU_2_1_REV_A`, records their currently selected addresses, separates telemetry health from control health, and gives the `/cps` dashboard a common view.

Coordination does not mean all robot decisions pass through Node V1. Normal Wi-Fi movement is sent directly from the browser to the selected robot. Each PIKU keeps its own movement, navigation, sensing, and fail-safe logic.

## What is `/cps`?

`/cps` is the main command-center page hosted by Node V1. When a phone or laptop is connected to the Node SoftAP, open:

```text
http://192.168.10.1/cps
```

The page is designed to show CPS Node V1, PIKU 2.0.1, and PIKU 2.1 Rev A Stage 4. It polls Node V1 locally and polls the robots at the endpoints selected by the peer registry. It can send robot commands using the appropriate direct Wi-Fi path, or use Node V1's explicitly selected nRF24 path for PIKU 2.1.

The reported final integration test physically passed with Node V1 and both PIKUs operating together. See [the physical-validation record](docs/STAGE4_COORDINATOR_PHYSICAL_VALIDATION.md) for the observed result and its evidence limits.

## How does Node V1 talk to robots?

There are two communication types:

1. **Wi-Fi and HTTP (primary):** dashboards, telemetry, robot commands, peer health, endpoint management, and shared router/phone-hotspot operation.
2. **nRF24 (secondary):** a bounded, optional experimental machine-to-machine control path between Node V1 and PIKU 2.1.

There is no automatic Wi-Fi-to-nRF failover. The PIKU 2.1 link is selected deliberately.

## Why is Wi-Fi primary?

Phones and laptops can use HTTP directly, and each robot already owns its local web API. Wi-Fi therefore supports the full dashboard, telemetry, setup, and control workflow. The firmware serves HTTP before slower background work and gives HTTP a second opportunity in every main-loop pass.

## Why is nRF secondary?

nRF24 is useful for experimental machine-to-machine communication, but it should not make the web interface slow. Generic nRF receive work is allowed only at a bounded cadence and processes a maximum number of packets each pass. It is skipped after important HTTP control. Active movement refresh and lease-expiry STOP remain high priority.

nRF initialization reporting `READY` does not prove complete peer packet exchange or automatic failover.

## What are SoftAP and STA?

**SoftAP** means Node V1 creates its own Wi-Fi network. Its SSID is `IUB-IRCPS`, and Node V1 uses `192.168.10.1`. This network stays available as the recovery and legacy integration path.

**STA** means Node V1 joins another Wi-Fi network as a client. That can be a home router, laboratory router, or phone hotspot. Node V1 can run SoftAP and STA at the same time.

The SoftAP passphrase is kept in private source configuration and is not shown in documentation.

## What happens with a phone hotspot?

The operator enters the hotspot name and password on the Node dashboard. Node V1 tries them as temporary candidate credentials. It saves them as the new last-known-good profile only after the connection remains stable for three seconds. If the attempt fails, the older working profile is preserved and restored. SoftAP remains available throughout.

The final baseline session used a `realme2pro` phone hotspot successfully.

## Why can the DHCP IP change?

The hotspot or router chooses the STA address using DHCP. It may choose a different address after a reboot or reconnection. The current address shown on the dashboard is authoritative for that session; an old observed address must not be written down as permanent.

`node-v1.local` may work when mDNS starts and the phone supports it, but not every platform resolves mDNS reliably.

## What is a peer registry?

The peer registry is a fixed two-entry address book for the two robots. It can record:

- logical identity and hostname;
- current IP and where that endpoint came from;
- recent registration evidence;
- a temporary manual private-IP override;
- last telemetry and control activity;
- selected and available transports.

Node V1 implements `GET /api/peers` and the registration, override, health, and control-session routes documented in `docs/API.md`. The final integrated test reported both robots registering with Node V1 and operating through `/cps`; the coordinator's source-side registry rules remain those documented here and in the API reference.

## What do ONLINE, STALE, and OFFLINE mean?

These are telemetry states:

- `ONLINE`: telemetry succeeded recently.
- `STALE`: a last-good result exists, but it is getting old.
- `OFFLINE`: no recent result is available.

Control uses a different set of states: `UNKNOWN`, `REACHABLE`, `DEGRADED`, and `UNREACHABLE`. Keeping them separate matters because a robot may still accept STOP or another control request even when its telemetry display is stale.

## How are environmental hazards monitored?

Fast MQ-2 and flame readings are serviced near the start of the loop, then `SafetyManager` updates the centralized alarm state. DHT22 is slower and runs as background sensing. The browser and TFT display the server-owned result rather than inventing separate alarm rules.

The default thresholds are engineering settings for this prototype. They are not industrial certification limits.

## How does the main loop prioritize communication?

The loop follows this order:

1. serve bounded HTTP work;
2. enforce movement lease expiry and required STOP/refresh;
3. read fast safety inputs;
4. serve HTTP again;
5. update telemetry and Wi-Fi maintenance;
6. when control was not just served, run DHT, generic nRF receive, TFT, and serial work;
7. yield to the platform.

This cooperative design avoids long application delays. STOP and active movement safety are control-critical, while slow or diagnostic work stays in the background.

## What files do what?

| Path | Purpose |
|---|---|
| `src/main.cpp` | setup and cooperative scheduling |
| `include/NodeConfig.h` | central constants and private SoftAP configuration |
| `include/PinConfig.h` | current GPIO assignments |
| `src/SensorManager.cpp` | environmental acquisition |
| `src/SafetyManager.cpp` | central alarm decisions |
| `src/NetworkManager.cpp` | SoftAP, STA, DHCP, mDNS, and last-known-good handling |
| `src/PriorityWebServer.cpp` | bounded synchronous HTTP handling |
| `src/PeerRegistry.cpp` | peer identities, endpoints, evidence, and health |
| `src/CommunicationManager.cpp` | APIs and request handling |
| `src/CpsDashboardAssets.cpp` | embedded `/cps` HTML/CSS/JavaScript |
| `src/RadioManager.cpp` | bounded nRF24 hardware and packet service |
| `src/PikuController.cpp` | nRF command sequence, refresh, lease, and STOP handling |
| `docs/API.md` | detailed HTTP contract |
| `docs/COMMUNICATION_ARCHITECTURE.md` | detailed communication design |
| `tools/validate_cps_assets.mjs` | static dashboard, route, and safety-invariant checks |

## How does it relate to PIKU 2.0.1 and PIKU 2.1?

PIKU 2.0.1 is the existing mobile CPS agent. PIKU 2.1 Advanced Firmware is the newer standalone mobile-robot foundation, and PIKU 2.1 Stage 4 adapts it for the shared CPS. Node V1 is the stationary environmental and coordination center that brings their system view together.

The current milestone is a reported physical pass for all three nodes together. Planned research beyond this frozen coordinator includes localization, mapping, vision/TinyML, measured communication studies, custom hardware, multi-agent missions, ROS 2, and SLAM; none of those future items is implemented here.
