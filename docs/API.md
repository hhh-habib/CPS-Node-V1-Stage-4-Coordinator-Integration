# Embedded HTTP API

Base URL is the currently used node address: normally the SoftAP address, the STA address, or the configured mDNS hostname. All assets and APIs are local; no internet/CDN is required.

## Dashboard assets

| Method | Route | Response |
|---|---|---|
| GET | `/` | Embedded SPA HTML |
| GET | `/dashboard.css` | Embedded CSS |
| GET | `/dashboard.js` | Embedded JavaScript |
| GET | `/cps` | Integrated mobile-first CPS command center HTML |
| GET | `/cps.css` | Command center CSS |
| GET | `/cps.js` | Command center JavaScript |

All dashboard asset routes return `Cache-Control: no-store, no-cache, must-revalidate` so older embedded assets cannot survive a firmware update in browser cache. The existing `/` route and its three original assets are unchanged by `/cps`.

`/cps` independently polls `/api/telemetry` and each registry-selected robot `/data` endpoint at nominal 1000 ms intervals with initial phases of 0/300/600 ms. Legacy `.21/.22` endpoints remain the AP-only fallback. Active movement changes the target interval to 1500 ms. Every source has an independent in-flight guard, 1800 ms short-lived AbortController, last-good timestamp, endpoint-generation check, and error state.

PIKU 2.0.1 controls use direct `GET /cmd?move=<direction>&seq=<n>` and `GET /mode?set=MANUAL|AUTO`. PIKU 2.1 direct Wi-Fi uses the same sequenced `/cmd` contract, `GET /speed?set=<0..100>`, and direct `/mode`; its alternate nRF24 path uses the Node V1 POST APIs below. The operator selects the PIKU 2.1 movement transport explicitly; there is no automatic failover.

## Telemetry

### `GET /api/telemetry`

Returns the current structured telemetry frame as JSON with `Cache-Control: no-store`. Serving it increments `communication.frames_served`.

`GET /api/telemetry` and `GET /api/ping` return `Access-Control-Allow-Origin: *` for read-only cross-node dashboards. Wi-Fi configuration and all state-changing routes, including PIKU control, do not enable cross-origin access.

Top-level fields:

| Field | Type | Meaning |
|---|---|---|
| `schema_version` | string | Telemetry contract version |
| `node_id` | string | Stable identity (`NODE-V1`) |
| `node_name` | string | Human-readable identity |
| `node_role` | string | `fixed_environment_rf_node` |
| `capabilities` | object | Environment, safety, Wi-Fi, nRF24 and TFT enabled; radar disabled |
| `seq` | integer | Monotonic telemetry-frame sequence |
| `uptime_ms` | integer | Node uptime from `millis()` |
| `frame_age_ms` | integer | Age of the current 4 Hz telemetry frame |
| `environment` | object | Environmental sensor payload |
| `nrf24` | object | Radio hardware, listener, counters and peer observation |
| `alarm` | object | Authoritative server safety state |
| `thresholds` | object | Current compiled safety thresholds |
| `wifi` | object | AP/STA link state |
| `system` | object | MCU/build/memory information |
| `communication` | object | HTTP application metrics |

### Environment and safety

`environment` preserves temperature, humidity, MQ-2 raw/filtered ADC, warm-up state, flame state, validity, and age fields. MQ-2 values are not ppm. `alarm` remains controlled only by `SafetyManager`; its mask is 1 high gas, 2 high temperature, and 4 flame. Threshold fields are unchanged.

### nRF24

- `hardware`: `READY` or `ERROR`.
- `initialized`, `chip_detected`, `listening`: explicit hardware/runtime booleans.
- `channel`, `data_rate`, `pa_level`: compiled radio configuration.
- `rx_packets`, `tx_success`, `tx_failure`: monotonic counters.
- `tx_attempts`: all attempted RF transmissions, including attempts made while RF hardware is unavailable.
- `last_rx_age_ms`, `last_tx_age_ms`: age or `null` when no event occurred.
- `peer`: RF reachability state, `ONLINE` or `OFFLINE`.
- `peer_reachable`: true while either a valid PIKU heartbeat or a successful valid-command RF ACK is within the 5000 ms peer freshness window.
- `peer_ever_seen`, `last_peer_proof_age_ms`: whether/when either reachability proof was last observed.
- `heartbeat_state`: `UNSEEN`, `FRESH`, or `STALE`; independent of RF peer reachability.
- `heartbeat_ever_seen`, `heartbeat_fresh`, `last_heartbeat_age_ms`: heartbeat-only diagnostics.
- `successful_ack_ever_seen`, `successful_ack_fresh`, `last_successful_ack_age_ms`: successful valid-command RF ACK diagnostics.
- `last_packet_type`, `last_source`: received-packet metadata.
- `last_rf_ack`: RF24 `write()` acknowledgement result for the most recent TX attempt, or `null` before one.

`nrf24.piku21_control` provides sender diagnostics: `last_command`, `last_value`, `last_sequence`, `last_tx_age_ms`, `active_movement`, controller lease state/active/expired/remaining time, timeout count, command TX success/failure counts, and the last command RF ACK result.

`peer: ONLINE` does not imply a fresh application heartbeat: a recent successful valid-command RF ACK is also direct reachability proof. Consult the separate heartbeat fields when diagnosing receive/listening availability.

### Wi-Fi, system and HTTP

`wifi` preserves AP SSID/IP/client count, STA configuration/connection/status/SSID/IP/RSSI/channel/quality, hostname and mDNS state. STA diagnostics add `candidate_active`, `lkg_available`, `reconnect_enabled`, `reconnect_count`, and `last_error`. Top-level Wi-Fi fields add `legacy_subnet_overlap` and `subnet_warning`. Saved passwords are never returned.

`system` reports MCU, firmware, build, free heap, free PSRAM and flash bytes.

`communication` reports the prior counters plus `peer_requests`, `control_session_requests`, `http_timeout_count`, `parser_timeout_count`, and `last_control_activity_age_ms`.

## Ping / link test

### `GET /api/ping`

Returns `ok`, node uptime and telemetry sequence. The dashboard runs 10 sequential requests and reports application-layer RTT and failed requests; this is not BER or RF packet-loss measurement.

## Wi-Fi control

- `GET /api/wifi/scan`: starts or polls an asynchronous scan and returns SSID, RSSI, channel and security presence. It never returns passwords.
- `POST /api/wifi/connect`: accepts required `ssid` and optional `password`, begins a RAM-only candidate association, and returns `202` with `persisted:false`. NVS is updated only after stable success.
- `POST /api/wifi/disconnect`: disconnects STA and suspends reconnect for the boot while retaining credentials.
- `POST /api/wifi/forget`: disconnects STA, clears stored credentials and leaves SoftAP active.

The former `POST /api/command` radar endpoint is removed.

All four provisioning operations return HTTP 409 `{"ok":false,"error":"CONTROL_ACTIVE"}` while an nRF movement lease or fresh direct-control session is active.

## Peer registry and control-session API

| Method | Route | Form fields | Result |
|---|---|---|---|
| GET | `/api/peers` | none | Compact two-peer endpoint/evidence, telemetry health, control health, transport, legacy address, and resolver state. |
| POST | `/api/peers/register` | `node_id`, optional `schema_version`, `capabilities`, `uptime_ms` | Registers only a known peer. The TCP remote address, not a claimed body IP, is authoritative. |
| POST | `/api/peers/override` | `node_id`, `ip` | Applies a RAM-only RFC1918 IPv4 emergency override; rejected during control. |
| POST | `/api/peers/override/clear` | `node_id` | Clears the override and returns to automatic resolution; rejected during control. |
| POST | `/api/peers/health` | `node_id`, `kind=telemetry|control`, `ok`, optional `rtt_ms`, `error`, `command`, `sequence`, `transport=wifi|nrf` | Accepts bounded same-origin dashboard observations. |
| POST | `/api/control/session` | `node_id`, `active=0|1` | Maintains a 2500 ms direct-control guard lease used only to protect provisioning. |

Known IDs are `PIKU_2_0_1` and `PIKU_2_1_REV_A`. Registration evidence expires after 15 s without renewal. Automatic selection is fresh registration, then bounded background discovery/cache when safely implemented, then legacy while STA is absent or the legacy SoftAP has a client. In this build mDNS peer lookup and cached-IP validation are explicitly disabled because available synchronous calls cannot satisfy the coordinator latency boundary and current robot `/ping` identity is insufficient. An explicit manual override intentionally bypasses automatic selection until cleared.

## PIKU 2.1 control

These state-changing endpoints accept URL-encoded form/query parameters using the existing `WebServer` request style. They intentionally have no cross-origin response header, so a controller served by Node V1 can call them same-origin without broadening the existing CORS policy.

| Method | Route | Parameter | Behavior |
|---|---|---|---|
| POST | `/api/piku21/drive` | `command=FORWARD|BACKWARD|LEFT|RIGHT` | A first direction or direction change sends immediately. The same currently active direction renews the 600 ms lease without immediate duplicate RF TX. |
| POST | `/api/piku21/stop` | none | Clears movement and lease state before sending STOP immediately. Repetition is safe. |
| POST | `/api/piku21/speed` | `percent=<integer>` | Clamps a syntactically valid integer to 0-100 and sends SPEED without creating or renewing a movement lease. |

A successful request means the command was validated and accepted. Responses include `rf_transmitted`: it is false only for a same-active-direction lease-only renewal. `rf_ack` reports the acknowledgement result of the most recent RF command; when `rf_transmitted=false`, no new RF ACK attempt occurred. Drive responses also include the active lease state; SPEED preserves movement only when its independently renewed lease is still fresh.

Controllers must renew the held direction approximately every 200-250 ms and send STOP immediately on button release, cancellation, page shutdown, or controller error. If renewals stop, Node V1 clears movement and transmits STOP at the 600 ms lease limit.

## Errors

API errors use `{"ok":false,"error":"code"}`. PIKU validation errors are `missing_command`, `invalid_drive_command`, `missing_percent`, and `invalid_percent`; existing Wi-Fi and not-found errors are unchanged. Errors increment `communication.api_errors`.
