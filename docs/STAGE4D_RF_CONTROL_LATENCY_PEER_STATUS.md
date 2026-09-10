# Stage 4D RF control latency and peer-status cleanup

## Scope and evidence boundary

Stage 4D is a narrow Node V1 scheduling and diagnostics change. It does not change the 12-byte protocol, RF configuration, Wi-Fi, sensors, TFT, PIKU firmware, the 600 ms Node controller lease, or the PIKU receiver's independent 750 ms failsafe. It does not add the final `/cps` dashboard.

The research lead reported the physical pre-change result: the PIKU peer was online while idle, Node peer status became stale/offline during held movement, RF ACK still succeeded, motors responded, and control latency was noticeable. Those observations motivated this cleanup; this repository validation did not upload or repeat the physical experiment.

## Movement scheduling

The first valid direction request and every direction change:

- set the active movement
- start or renew the 600 ms controller lease
- transmit the requested direction immediately
- reset the 250 ms scheduled movement-refresh origin

A repeated request for the same direction while its controller lease is active:

- renews the 600 ms controller lease
- does not transmit RF immediately
- does not allocate a command sequence
- does not reset the scheduled movement-refresh origin
- does not increment RF TX counters

The existing `PikuController::update()` path is therefore the sole source of repeated direction RF packets at the unchanged 250 ms interval. The Stage 4C browser continues renewing the HTTP lease every 200 ms.

STOP remains immediate and clears movement/lease state before RF transmission. SPEED behavior is unchanged.

Drive API responses now include `rf_transmitted`. It is `false` for a same-active-direction lease-only renewal and `true` for the first command or a direction change. `rf_ack` remains the last RF command acknowledgement result; it is not a new ACK when `rf_transmitted=false`.

## Peer reachability and heartbeat diagnostics

RF peer reachability is `ONLINE` while either of these proofs is no older than the unchanged 5000 ms peer freshness window:

1. a valid 12-byte protocol-version-matching heartbeat received from PIKU 2.1 Rev A
2. a successful RF24 auto-ACK for a valid Node V1 command packet sent through the configured PIKU writing pipe

Heartbeat observation remains independent. Telemetry exposes peer reachability/proof age, heartbeat state/freshness/age, successful-ACK freshness/age, the latest ACK result, active movement, controller lease, and RF TX attempt/success/failure counters.

A stale heartbeat can therefore coexist with `peer=ONLINE` while recent valid command transmissions continue receiving RF ACKs.

## Preserved RF and safety baseline

- channel 76
- 250 kbps
- CRC16
- auto acknowledgement enabled
- retry delay/count 5/8
- PA LOW
- exact 12-byte packet with existing static layout assertions
- `NV101` Node receive address and `P21RA` PIKU writing address
- `stopListening() -> write() -> startListening()` for initialized TX
- 250 ms Node movement RF refresh
- 600 ms Node controller lease
- 750 ms PIKU receiver failsafe (PIKU firmware unchanged)

## Build and static validation

On 2026-09-08, the final Stage 4D source state passed `pio run -t clean` followed by a full `pio run` for `esp32-s3-n16r8`.

- Result: PASS
- Compiler warnings: none
- RAM: 48,352 / 327,680 bytes (14.8%)
- Flash: 883,013 / 6,553,600 bytes (13.5%)
- Dashboard JavaScript/HTML asset check: PASS, 127 unique IDs
- Upload: not performed

The successful clean action was followed by the workstation's existing PlatformIO telemetry-cache permission traceback. The from-clean compile/link completed successfully without warnings.

Static source-path inspection confirmed that same-active-direction renewal returns before `transmit()`, while first/changed directions reach immediate `transmit()` and the unchanged scheduler still uses `PIKU_MOVEMENT_REFRESH_MS`. Physical latency, TX cadence, peer behavior, STOP timing, and failsafes remain to be reverified on hardware after a separately authorized upload.
