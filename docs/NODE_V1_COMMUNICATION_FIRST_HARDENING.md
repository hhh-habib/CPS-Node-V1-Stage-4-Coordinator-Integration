# Node V1 Communication-First Hardening

## Status

Node V1 side implemented and build verified. Physical timing, RF behavior, and three-node shared-router behavior remain unverified. Robot compatibility patches are required before arbitrary-hotspot validation.

## Architecture retained

CPS Node V1 remains the fixed environmental/safety node, primary coordinator, and `/cps` host. Normal robot telemetry and Wi-Fi movement remain direct browser-to-robot HTTP. PIKU 2.1 nRF24 remains an explicitly selected secondary path through Node V1. No robot repository was changed.

## Communication-first scheduler

The old loop placed HTTP after sensor, network, generic RF, controller, and telemetry work. The new cooperative order is:

1. bounded HTTP service;
2. nRF movement lease expiry/required refresh;
3. fast MQ-2/flame sensing and safety evaluation;
4. second bounded HTTP service;
5. telemetry sequence and critical Wi-Fi state maintenance;
6. when no control was just serviced: DHT, generic nRF RX, TFT, and serial diagnostics;
7. yield.

This does not weaken local safety or the robot-side 750 ms failsafe. Control activity skips only background work for that pass.

## Bounded HTTP ownership

`PriorityWebServer` subclasses the installed synchronous Arduino `WebServer`; routes and payloads remain compatible. An accepted slow/partial client gets a 250 ms initial/data/parse window, POST and send windows are 1000 ms, and close is 250 ms. Timeout and parser-timeout counters are exposed in Node telemetry. TCP no-delay is set on the accepted client as required by the proven implementation.

PIKU nRF STOP ordering remains: clear local movement/lease state, transmit STOP, then format/send the response. Static validation asserts this ordering and the browser's newest-only pending movement/sequence behavior.

## Wi-Fi last-known-good transaction

Stored credentials are loaded as the last-known-good (LKG) profile. A submitted candidate is bounded and held only in RAM. Association proceeds non-blockingly while SoftAP remains active. After three stable connected seconds it is promoted to NVS. Authentication/no-AP/20 s timeout failure discards the candidate and restores/reconnects the old LKG. Only Forget clears NVS. Ordinary Disconnect preserves LKG and suspends retry for the boot. Confirmed LKG authentication failure suppresses further automatic churn until an operator submits a new connect request or the unit reboots. Ordinary link loss otherwise uses the existing 15 s cadence. mDNS ends on loss and restarts after STA recovery.

Scan, connect, disconnect, Forget, and manual endpoint changes return `CONTROL_ACTIVE` during a Node-owned nRF lease or a fresh `/cps` direct-control session. Direct sessions expire after 2500 ms if the browser disappears. STA overlap with legacy `192.168.10.0/24` is reported; operators should select another external subnet.

## nRF24 secondary policy

The protocol version, packet layout, addresses, channel 76, CRC-16, sequence/restart behavior, 250 ms movement refresh, 600 ms Node lease, and STOP failsafe are unchanged. Generic receive service is now eligible every 10 ms, processes at most four packets, and is skipped after important HTTP control. RF24 retry configuration is delay 5/count 3 instead of count 8. There is no Node heartbeat or application rapid retry loop. Active movement refresh and lease-expiry STOP execute before background gating.

## Peer registry

`PeerRegistry` is a fixed two-record component keyed by the existing IDs `PIKU_2_0_1` and `PIKU_2_1_REV_A`. It stores identity metadata, current endpoint/source/timestamp, registration/manual/legacy evidence, telemetry attempt/success/error, control attempt/success/failure/RTT/command/sequence/error, health states, and selected/available transports. Bounded character arrays and fixed peer count limit memory growth.

Fresh TCP-source registration has a 15 s evidence lifetime. Legacy `.21/.22` fallback is selected while STA is absent or a client is using the legacy SoftAP. Manual RFC1918 overrides are RAM-only and explicitly take operational precedence until cleared. The planned automatic evidence order remains registration, background mDNS, identity-validated cache, legacy when appropriate, then operator recovery. Background robot mDNS lookup is disabled because the available resolver may block. Cached addresses are disabled because current robot identity endpoints cannot safely validate the expected logical ID. These limitations are surfaced by `/api/peers`; they are not represented as completed discovery.

## Dynamic `/cps` behavior

The command center fetches `/api/peers` at startup and every five seconds, retaining the legacy defaults if the registry is unreachable. Robot telemetry/control remains direct. A hold freezes endpoint and transport. If a registry endpoint changes during motion, JavaScript increments the generation, clears the pending direction/hold, sends best-effort STOP to the old frozen path, ends the coordinator guard session, applies the new endpoint, and requires a fresh press. There is no automatic motion transfer.

Manual private-IPv4 set/clear controls, endpoint source, telemetry ONLINE/STALE/OFFLINE, control UNKNOWN/REACHABLE/DEGRADED/UNREACHABLE, control success/error/RTT, selected transport, and PIKU 2.1 nRF availability are shown compactly. Existing staggered one-in-flight polling, AbortController timeouts, last-good telemetry, alarms, movement sequences, deadman renewal, explicit/pointer/page STOP, and change-checked rendering remain.

## Compatibility boundary

Legacy Node `.1`, PIKU 2.0.1 `.21`, PIKU 2.1 `.22`, and `IUB-IRCPS` operation remain compiled. Existing robot `/data`, `/cmd`, `/mode`, and PIKU 2.1 `/speed` contracts are unchanged. Node V1 is ready to receive future registrations, but full shared-router direct control is not ready until robot-side CORS permits the dynamic coordinator origin, PIKU 2.0.1 stops persisting an arbitrary DHCP address as a fixed assumption, and both robots periodically register from their actual connection.

## Telemetry cache decision

Telemetry caching is deferred. The approximately 2.3 KB response is built only when requested, and introducing cache invalidation across live safety/control counters would add compatibility and truthfulness risk after the higher-priority scheduler changes. The measured build adds only static registry/server state; runtime heap must still be checked physically.

## Validation and physical work

Static validation covers JavaScript syntax/IDs/routes, local assets, health/peer scenarios, bounded timeouts, LKG persistence placement, provisioning guard, nRF cadence/retries, STOP ordering, hold endpoint freeze, and existing movement/alarm invariants. PlatformIO clean build results are recorded in the final mission report. No latency, power, radio range, or physical safety claim is made until instrumented testing.

The final clean PlatformIO build used Espressif32 platform 7.0.1, Arduino framework 3.20017.241212, WebServer 2.0.0, and RF24 1.6.1. It completed without compiler warnings, using 49,064 of 327,680 RAM bytes (15.0%) and 981,413 of 6,553,600 application-flash bytes (15.0%).

## Next physical validation session

Use raised wheels/clear space first and keep a physical power cutoff available.

1. Node standalone: boot twice; verify TFT, fast sensors, DHT, alarms, SoftAP, `/`, `/cps`, STA association, mDNS restart, and telemetry fields.
2. HTTP priority: run all three pollers; hold movement and issue STOP; repeat while a test client sends an incomplete request/header and confirm the timeout counters advance without multi-second dashboard loss.
3. Wi-Fi LKG: establish a good profile and reboot; submit a bad password and an absent SSID; verify candidate error then recovery of the old profile after reboot; verify Disconnect retains it, Forget alone removes it, and SoftAP never disappears.
4. nRF: test with peer present, absent, and powered off during a hold. Verify ACK reporting, 250 ms refresh, 600 ms Node lease STOP, robot 750 ms failsafe, explicit STOP, retry count behavior, and responsive Wi-Fi throughout.
5. Legacy three-node CPS: verify Node `.1`, P20 `.21`, P21 `.22`, all `/data` feeds, MANUAL/AUTO transitions, each direction at low speed, releases, explicit STOP, alarms/hazards, and Wi-Fi/nRF transport switching without movement transfer.
6. Registry: inspect legacy sources; apply/clear each manual private IP; attempt invalid/public input; change an endpoint during a hold and verify old-path STOP plus fresh-press requirement; let a test registration expire and verify fallback/unresolved behavior.
7. Shared router, only after robot patches: test phone hotspot and home router, DHCP changes, robot/Node reboot order, periodic registrations, direct CORS control, endpoint recovery, and the overlap warning with a deliberately conflicting lab subnet.
8. Soak: run all three nodes for 20-30 minutes with telemetry, repeated low-speed holds/stops, alarm clear cycles, Wi-Fi reconnect, one robot reboot, and absent/present nRF transitions. Record timeout counts, heap minimum, command RTT, missed STOPs, and recovery times.

## Required future robot compatibility patches

PIKU 2.0.1 must stop treating one DHCP result as a persistent fixed endpoint, retain its existing legacy static fallback, expose a logical-identity `/ping` response suitable for cache validation, periodically register `PIKU_2_0_1` with Node V1 using the TCP source address, and allow the actual Node coordinator origin for `/data`, `/cmd`, and `/mode` without opening unrestricted state-changing CORS.

PIKU 2.1 Stage 4 must retain its RF protocol/failsafe and legacy `.22` path, expose logical identity on `/ping`, periodically register `PIKU_2_1_REV_A`, and replace its fixed coordinator-origin CORS assumption with a bounded configured/registered Node origin for `/data`, `/cmd`, `/mode`, and `/speed`. Neither patch should proxy normal Wi-Fi movement through Node V1.
