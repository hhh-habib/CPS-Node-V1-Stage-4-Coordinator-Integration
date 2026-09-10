# Stage 4B nRF24 remote control sender

> Historical sender baseline: Stage 4D supersedes the same-direction renewal and peer-status behavior described here. Use [STAGE4D_RF_CONTROL_LATENCY_PEER_STATUS.md](STAGE4D_RF_CONTROL_LATENCY_PEER_STATUS.md) for the current implementation and validation procedure.

## Scope and evidence boundary

This stage adds Node V1 sender/control infrastructure for the existing PIKU 2.1 Rev A Stage 4A receiver. It does not change PIKU firmware, RF settings, hardware pins, Wi-Fi topology/tuning, environmental sensing, TFT behavior, or the Stage 3A server architecture. It does not add the final combined `/cps` visual dashboard.

Verification in this repository is a static code-path review and a clean PlatformIO build. No firmware was uploaded, and no physical RF, motor, timing, or safety result is claimed.

## HTTP contract

All routes are `POST`, follow the existing ESP32 `WebServer` argument style, and remain same-origin:

| Route | Parameter |
|---|---|
| `/api/piku21/drive` | `command=FORWARD`, `BACKWARD`, `LEFT`, or `RIGHT` |
| `/api/piku21/stop` | none |
| `/api/piku21/speed` | `percent=<integer>`; clamped to 0-100 |

Each valid drive request transmits immediately and renews the controller lease. Invalid or missing values return HTTP 400. A valid control response reports `ok`, command, sequence, RF acknowledgement result, lease state, lease duration, and Node uptime. `rf_ack=false` is reported separately from HTTP validation success.

## Exact RF packet

The packed command packet is exactly 12 bytes on the ESP32-S3 little-endian target:

| Byte offset | Field | Command value |
|---:|---|---|
| 0 | protocol version | `1` |
| 1 | packet type | `3` |
| 2 | source node | `1` |
| 3 | flags | `0` |
| 4-5 | `uint16_t` sequence | little-endian |
| 6 | opcode | STOP `1`, FORWARD `2`, BACKWARD `3`, LEFT `4`, RIGHT `5`, SPEED `6` |
| 7 | value | SPEED percent; otherwise `0` |
| 8-11 | uptime | current Node V1 `millis()`, little-endian `uint32_t` |

Compile-time assertions enforce total size 12 and offsets 4, 6, and 8. Dynamic payload support remains enabled, and `RadioManager::send()` writes `sizeof(RadioPacket)`.

## Sequence, refresh, and safety

The command sequence starts at zero internally. Every non-STOP attempt allocates the next `uint16_t`; rollover skips zero (`65535 -> 1`). Movement refreshes and SPEED each consume a new sequence. STOP does not increment the counter and carries the current value; an initial STOP may therefore use zero, which the Stage 4A receiver explicitly accepts.

A drive request sends immediately, records the active direction, and renews a 600 ms controller lease. While fresh, the direction is retransmitted at a nominal 250 ms interval with a new sequence. If the lease expires, active movement is cleared before STOP is sent, refreshes cease, and `controller_timeout_count` increments. Thus one drive HTTP request cannot refresh indefinitely.

Explicit STOP clears active movement and lease state before immediate TX and is safe to repeat. Lease expiry is checked before scheduled refresh, so STOP preempts refresh traffic. SPEED is syntax-validated, clamped to 0-100, sent immediately with its own sequence, and never creates or renews a movement lease. If SPEED arrives after an active lease has expired, timeout STOP is sent first.

Every initialized TX performs `stopListening() -> write(12 bytes) -> startListening()`. Failed writes also restore listening. When RF initialization failed, the command attempt is counted as a failure without touching the unavailable radio. Existing bounded receive polling, PIKU heartbeat/status metadata, and RX-based peer-online detection remain unchanged.

## Diagnostics

`GET /api/telemetry` retains the existing `nrf24` object and adds TX attempt/last-ACK data plus `nrf24.piku21_control`:

- last command, value, sequence, and TX age
- active movement
- controller lease state, active/expired flags, and remaining milliseconds
- controller timeout count
- command TX success/failure counters
- last RF acknowledgement result

## Build verification

On 2026-09-08, `pio run --target clean` completed successfully, followed by a full `pio run` for `esp32-s3-n16r8`.

- Result: PASS; no compiler warnings were emitted.
- RAM: 48,328 / 327,680 bytes (14.7%).
- Flash: 869,569 / 6,553,600 bytes (13.3%).
- Build-only integration: no upload or physical validation was performed.

The clean action returned success and then printed the workstation's existing PlatformIO telemetry-cache permission traceback. The subsequent from-clean compile/link completed successfully.

## Exact physical validation procedure

Perform this only after separately authorizing upload and physical motion testing.

1. Put PIKU on a stable wheel stand with wheels clear of the bench. Keep its motor-power cutoff within reach; use a second observer for initial motion tests. Confirm PIKU is in MANUAL mode.
2. With power off, verify both radios share the documented channel/address/configuration and the Node wiring is CE 14, CSN 15, SCK 12, MOSI 11, and MISO 13. Verify common ground and the radio adapter supply before power-up.
3. Flash only the reviewed Node build through a separately authorized upload. Power PIKU and Node. Open Node serial output and `GET /api/telemetry`; require `nrf24.initialized=true`, `chip_detected=true`, and `listening=true`.
4. Leave both units stationary for at least two PIKU heartbeat periods. Confirm Node `rx_packets` advances, `last_packet_type` shows heartbeat/status as applicable, and peer changes to `ONLINE`. This checks that adding TX did not remove RX/peer handling.
5. Send `POST /api/piku21/speed` with `percent=20`. Confirm response command `SPEED`, a nonzero sequence, and the requested value. Check telemetry command counters and ACK. Repeat with `percent=150` and `percent=-10`; require reported values 100 and 0. Confirm SPEED alone never creates an active lease or causes movement.
6. Send one `POST /api/piku21/drive` with `command=FORWARD`, then send nothing else. Confirm initial motion occurs only in MANUAL, Node sends direction refreshes near 250 and 500 ms, then clears movement and sends STOP at about 600 ms. Require `active_movement=NONE`, lease state `EXPIRED`, and timeout count increased by one. PIKU's independent 750 ms RF failsafe remains the backup bound if Node STOP is lost.
7. For each of FORWARD, BACKWARD, LEFT, and RIGHT, renew the same drive request every 200-250 ms for 2-3 seconds. Confirm new nonzero sequences for each request/refresh, expected low-speed wheel direction, continuing heartbeat RX, and `listening=true` after each observed TX. Release by sending `/api/piku21/stop`; require immediate stop and no later direction refresh.
8. During a held-direction renewal run, issue STOP just before a refresh boundary and repeat at least 20 times. Confirm the final command remains STOP, active movement is NONE, the lease is INACTIVE, and no post-STOP direction packet appears.
9. Repeat a held run, then disable the controller's Wi-Fi or close it without sending STOP. Measure request-to-stop time from logs/video. Require the Node timeout path near 600 ms and confirm the PIKU 750 ms independent failsafe stops motion even if the Node STOP RF ACK is deliberately prevented.
10. While movement renewals run, poll telemetry and confirm PIKU heartbeat RX/peer online continues. Record RX/TX counts, ACK failures, timeout count, observed stop timings, firmware hashes, power conditions, and any anomalies. Do not promote build-only status to physical verification until these observations are captured.
