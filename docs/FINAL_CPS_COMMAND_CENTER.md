# Final CPS Command Center

## Scope

`GET /cps` is an isolated, mobile-first integration view hosted by CPS Node V1. It does not replace or modify the existing `/` dashboard and does not alter any PIKU firmware, RF protocol/settings, controller lease, receiver failsafe, sensor, safety, navigation, or Wi-Fi behavior.

## Data paths

| Card | Telemetry | Control |
|---|---|---|
| CPS Node V1 | `GET /api/telemetry` (same origin) | None added |
| PIKU 2.0.1 | Registry-selected `/data`; legacy `.21` fallback | Direct browser sequenced `/cmd` and `/mode` at the frozen selected endpoint |
| PIKU 2.1 Rev A | Registry-selected `/data`; legacy `.22` fallback | Operator-selected direct Wi-Fi at the frozen endpoint or same-origin Node V1 nRF24 APIs |

The PIKU Stage 3 integrations already allow legacy coordinator-origin traffic. No PIKU-side change is made here. PIKU 2.0.1 has no speed endpoint, so the command center does not present an unsupported speed control. Arbitrary shared-router origins still require robot-side CORS/registration compatibility work.

## Scheduling and fault isolation

The three telemetry loops start at phases 0, 300, and 600 ms and target a 1000 ms interval. While either movement pad is held, the target becomes 1500 ms. Each source has its own in-flight guard, timer, short-lived 1800 ms AbortController, error field, last-success timestamp, and retained last-good payload. A slow, malformed, restarted, offline, or CORS-blocked node cannot stop either other poll or a control request.

Browser freshness is `ONLINE` through 3000 ms since the last successful response, `STALE` from above 3000 through 8000 ms, and `OFFLINE` after 8000 ms or before the first success. Last-good values remain visible. Hazards from a non-online source are explicitly labelled `LAST KNOWN` rather than current `ACTIVE`.

## Control safety and latency

PIKU 2.0.1 directions use its existing monotonically sequenced `/cmd` contract. A direction is sent on pointer down and renewed every 250 ms while held. STOP receives a newer sequence, clears the local hold/pending state first, and is sent immediately; the sequence ordering prevents an older delayed direction from superseding STOP. Direction controls wait for one `/data` response to synchronize the sequence and require the last-known mode to be `MANUAL`; STOP is still available before sequence synchronization using the receiver's documented fail-safe STOP acceptance.

PIKU 2.1 defaults to direct Wi-Fi. In Wi-Fi mode, directions use increasing nonzero `.22` command sequences and a bounded newest-only 250 ms refresh. In nRF24 mode, directions use Node V1 immediately and renew the browser/controller lease every 200 ms; Stage 4D leaves the Node scheduler as the sole source of 250 ms movement RF refresh packets. Speed input is throttled to 150 ms and uses `.22/speed` or Node V1 `/api/piku21/speed` according to the selected link; speed never starts movement.

Changing PIKU 2.1 link, mode, or resolved endpoint invalidates the old movement generation, clears timers and pending work, dispatches STOP on the old/current frozen transport, and never transfers movement. Mode then uses the selected Wi-Fi endpoint and remains unconfirmed until telemetry changes. A recent control success remains distinct from briefly stale telemetry, but no health display bypasses the confirmed-MANUAL requirement or robot failsafe. STOP remains available.

Telemetry and controls have separate request functions and never share controllers, signals, timeout handles, in-flight flags, or queues. Every control attempt owns a new controller, so an aborted request cannot poison a later press. Pointer capture prevents small captured pointer excursions from generating false STOP; release, cancellation, explicit STOP, visibility loss, and page hide clear movement state before the appropriate transport STOP.

## Shared awareness

The global state is `CRITICAL` when any retained node report contains a critical hazard, otherwise `WARNING` for a caution/hazard, `DEGRADED` when no hazard is reported but any telemetry source is not online, and `NORMAL` only when all sources are online with no active hazard. The command center reports flame, raw/filtered MQ-2 risk state (never ppm), temperature/environment alarms, and useful robot obstacle safety alarms without inventing unavailable measurements.

Node V1 RF reachability uses the server's `peer_reachable` value, which is proven by a recent heartbeat or successful valid-command ACK. Heartbeat freshness and last RF ACK remain separately displayed.

## Five-minute physical freeze test

Use a clear test area or raise the drive wheels for the first pass.

1. `0:00-0:30` - Join the central network, open `/cps`, and confirm the three cards progress independently to `ONLINE`; verify Wi-Fi is the default PIKU 2.1 link.
2. `0:30-1:15` - Put PIKU 2.0.1 in MANUAL. Hold each direction for about two seconds, release outside/inside the button, and press STOP. Confirm every release stops and no command queue continues afterward.
3. `1:15-1:40` - Select PIKU 2.0.1 AUTO and confirm the robot uses only its local obstacle/navigation behavior; return to MANUAL and confirm telemetry reports it before directions enable.
4. `1:40-2:25` - Put PIKU 2.1 in MANUAL with Wi-Fi selected. Exercise every direction, STOP, and speed at low/mid/high settings. Confirm direct `.22` response and release STOP.
5. `2:25-3:10` - Select nRF24. Confirm the old Wi-Fi path is stopped first, then exercise every direction and STOP. Watch peer reachability, heartbeat, ACK, active RF movement, and controller lease separately.
6. `3:10-3:35` - While holding a slow nRF direction, use a second touch to select Wi-Fi. Confirm immediate old-path nRF STOP, no movement transfer, and movement resumes only after a new Wi-Fi direction press. Repeat Wi-Fi to nRF.
7. `3:35-4:00` - Select PIKU 2.1 AUTO. Confirm mode transition stops MANUAL activity and local autonomy runs. Press STOP once to verify operator stop, then press AUTO again to re-arm through the existing mode-command behavior.
8. `4:00-4:30` - Trigger the already validated flame test one node at a time. Confirm the source/event/severity and global status change without invented MQ-2 ppm values, then clear the stimulus.
9. `4:30-4:50` - In MANUAL at low speed, hold a direction and hide the page. Confirm STOP, return to `/cps`, and verify controls recover without refresh or aborted-signal errors.
10. `4:50-5:00` - Confirm fallback links, selected-link summary, all node freshness states, and that the original `/` dashboard still opens.
