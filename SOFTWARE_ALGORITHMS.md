# CPS Node V1 Stage 4 — Software Algorithms

This guide explains the coordinator firmware that is implemented in this repository. It is written for researchers, judges, students, teammates, and future developers. Timing values and behavior below were checked against the frozen Stage 4 source. For route-level details, see [the API reference](docs/API.md).

## A. What CPS Node V1 does

CPS Node V1 is the fixed environmental sensing and coordination node of the IUB-IRCPS distributed robotics platform. It is **not** another mobile robot.

Its implemented jobs are:

- sensing temperature, humidity, relative MQ-2 response, and a digital flame signal;
- producing a single environmental safety/alarm state;
- hosting the central `/cps` dashboard;
- accepting registrations for the two known PIKU peers;
- resolving current robot endpoints and exposing their evidence;
- monitoring telemetry health separately from control health;
- coordinating SoftAP and optional STA Wi-Fi communication;
- supporting human-in-the-loop supervision and robot commands; and
- providing bounded, explicitly selected nRF24 communication for PIKU 2.1.

The PIKU robots retain their own local sensing, autonomy, movement control, and fail-safe behavior.

## B. Overall algorithm

```text
Environment
    ↓
Node V1 sensors
    ↓
Safety / hazard state
    ↓
Telemetry + coordinator state
    ↓
/cps dashboard
    ↓
Human operator
    ↓
Robot commands
    ↓
PIKU mobile agents
    ↓
Updated telemetry
    ↻
```

This is a supervised feedback loop, not a centralized replacement for robot autonomy. The browser combines Node V1 and robot telemetry into one view. Normal Wi-Fi robot commands travel directly from the browser to each robot; Node V1 does not proxy every movement request.

## C. Algorithm 1 — Boot / initialization

The actual `setup()` order is deliberately simple:

1. Start the serial interface and print MCU/memory identification.
2. Start `SensorManager`; configure MQ-2 and flame inputs, start DHT22, and take initial readings.
3. Start `SafetyManager` in the no-alarm state.
4. Start `DisplayManager`; initialize shared SPI and the ST7735S TFT.
5. Start `RadioManager`; join the initialized SPI bus and attempt nRF24 setup. Failure is reported but does not stop Node services.
6. Start `NetworkManager`; load the validated last-known-good (LKG) STA profile, create the `IUB-IRCPS` SoftAP at `192.168.10.1`, and begin an optional STA association if configured. mDNS is attempted cooperatively after STA connectivity exists.
7. Start `TelemetryManager` with sequence 1 and a current frame timestamp.
8. Start `CommunicationManager`; register dashboard, Wi-Fi, peer, health, control-session, and nRF control routes, then start `PriorityWebServer`.

`PeerRegistry` is constructed before `setup()` with two fixed logical identities and safe empty runtime evidence. `PikuController` also begins with no active movement lease. No boot step initiates robot movement.

## D. Algorithm 2 — Communication-first main loop

The implemented cooperative priority order in `src/main.cpp` is:

1. Update peer resolution and service one bounded HTTP/control opportunity.
2. Enforce the PIKU 2.1 nRF movement lease, including required refresh or expiry STOP.
3. Acquire fast MQ-2/flame data and update environmental safety state.
4. Update peer resolution and offer HTTP/control service a second time.
5. Advance telemetry sequencing and perform Wi-Fi/mDNS/candidate/LKG maintenance.
6. If no important control request was just serviced, read the slower DHT22, process bounded generic nRF receive work, refresh the TFT, and emit rate-limited serial diagnostics.
7. Yield cooperatively to the platform.

Communication and STOP handling appear early and twice where appropriate so slower sensing, display, diagnostics, or background RF work cannot routinely delay them. `PriorityWebServer` also bounds synchronous client ownership windows. This is cooperative priority scheduling; it is not a certified hard-real-time guarantee and this repository does not claim instrumented latency bounds.

## E. Algorithm 3 — Environmental sensing

`SensorManager` produces one `SensorSnapshot`:

- **MQ-2:** sampled every 100 ms through a 12-bit ADC. A 16-sample moving average produces `gasFiltered`; the first 60 seconds are marked as warm-up.
- **Flame input:** active-low digital sampling every 100 ms.
- **DHT22:** temperature and humidity attempted every 2.5 seconds, with validity and last-valid timestamps retained.

`SafetyManager` converts that snapshot into the server-owned `NORMAL` or `ALARM` state and a cause mask:

- high gas: set at filtered raw ADC ≥ 2500 for 1.5 s; clear at ≤ 2300 for 0.5 s;
- high temperature: set at ≥ 50 °C for 1 s; clear at ≤ 47 °C for 0.5 s; and
- flame: set after 100 ms detected; clear after 0.5 s clear.

Gas alarm evaluation is disabled during MQ-2 warm-up. These are compiled prototype engineering thresholds. MQ-2 output is qualitative/relative raw ADC evidence unless the installed sensor is separately calibrated; it is not certified ppm. CPS Node V1 is research equipment, not industrial or life-safety-certified hazard detection equipment.

## F. Algorithm 4 — Wi-Fi AP + STA

### SoftAP

Node V1 creates the `IUB-IRCPS` SoftAP at `192.168.10.1`. It stays available whether STA is absent, connecting, or connected, providing a recovery path and the legacy `.21`/`.22` robot subnet.

### STA

STA mode can join a router, home Wi-Fi, laboratory network, or phone hotspot while SoftAP remains active. The external network assigns the STA address by DHCP, so that address is session-dependent. Simultaneous AP + STA operation with the `realme2pro` hotspot is physically recorded.

### Candidate and validated LKG transaction

```text
new profile → RAM-only candidate → association succeeds
            → stable for 3 seconds → persist as validated LKG

candidate fails authentication, cannot find AP, or reaches 20-second timeout
            → discard candidate → restore/reconnect previous validated LKG
```

Unexpected LKG link loss uses cooperative 15-second reconnect attempts. A confirmed LKG authentication failure suppresses repeated churn until a new request or reboot.

**Disconnect** ends STA for the current boot, disables retries, and preserves the stored LKG. **Forget** also clears the stored LKG. Neither operation removes the SoftAP. Password values are never returned by telemetry and are intentionally omitted here.

mDNS may expose `node-v1.local` after STA association, but platform support varies. The active IP remains the dependable fallback.

## G. Algorithm 5 — Peer registration

Known robots periodically register at:

```http
POST /api/peers/register
```

The accepted logical identities are `PIKU_2_0_1` and `PIKU_2_1_REV_A`. Optional bounded metadata includes schema version, capabilities, and robot uptime.

Node V1 ignores any claimed body address: `CommunicationManager` obtains the TCP connection's remote IP and passes that address to `PeerRegistry`. Registration is rejected for unknown identities, non-private source addresses, or oversized metadata. Accepted registration evidence remains fresh for **15 seconds** and must be renewed.

## H. Algorithm 6 — Peer registry / endpoint resolution

Each of the two fixed records tracks logical identity, display name, hostname, legacy IP, registration IP and age, manual override, selected endpoint/source, telemetry observations, control observations, and selected/available transport.

The implemented selection order is:

1. RAM-only manual private-IPv4 override, until explicitly cleared;
2. fresh TCP-source registration, no more than 15 seconds old;
3. legacy SoftAP fallback (`192.168.10.21` or `.22`) when STA is absent or a SoftAP client is present; otherwise
4. unresolved.

Peer mDNS lookup and cached-address selection are explicitly disabled in this build because their boundedness or logical-identity validation is insufficient. They must not be described as universal discovery mechanisms.

DHCP does not permanently break endpoint resolution: after a robot receives a different private address, its next accepted registration replaces the previous registration evidence. A manual override can provide bounded operator recovery.

## I. Algorithm 7 — Telemetry health

The peer registry records dashboard-reported telemetry attempts and successes. Health is based on the age of the last success:

| State | Implemented rule |
|---|---|
| `ONLINE` | last success is no more than 3,000 ms old |
| `STALE` | last success is older than 3,000 ms but no more than 8,000 ms old |
| `OFFLINE` | no success has occurred, or the last success is older than 8,000 ms |

The browser uses the same 3-second and 8-second freshness boundaries for its local display. This state answers “Is recent telemetry arriving?” It does not prove whether a control endpoint can accept a command.

## J. Algorithm 8 — Control health

Control observations are intentionally separate:

| State | Implemented rule |
|---|---|
| `UNKNOWN` | no control attempt has been reported |
| `REACHABLE` | a success occurred within 8,000 ms and no later failure exists |
| `DEGRADED` | a recent success is followed by a failure, or fewer than three consecutive failures exist without a fresh success |
| `UNREACHABLE` | no fresh success exists and at least three consecutive failures have been reported |

`DEGRADED` therefore means mixed/recently failing or not-yet-conclusive control evidence, not total loss. A telemetry feed can be stale while STOP/control is still reachable, and a recent command can succeed while displayed telemetry is old.

The `/cps` global badge is `NORMAL` only when all three telemetry sources are online and no hazard is reported. It becomes `DEGRADED` for non-online telemetry, `WARNING` for reported hazards, or `CRITICAL` when any reported hazard is critical.

## K. Algorithm 9 — `/cps` dashboard

Node V1 serves the central operator dashboard at `/cps`. The embedded page:

- polls Node V1 at `/api/telemetry`;
- polls both robots' `/data` endpoints using the current peer-registry resolution;
- retains last-good values and labels their freshness;
- displays environment, robot state, hazards, endpoint source, telemetry health, control health, and transport diagnostics;
- lets an operator choose modes, issue held movement/STOP commands, set PIKU 2.1 speed, choose its Wi-Fi or nRF path, and manage emergency private-IP overrides; and
- reports bounded browser observations back to Node V1's peer-health API.

Normal PIKU Wi-Fi telemetry and control are direct browser-to-robot HTTP. Only the explicitly selected PIKU 2.1 nRF path uses same-origin Node V1 control APIs and the radio subsystem. Centralized visibility therefore does not make Node V1 a compulsory proxy for robot operation.

## L. Algorithm 10 — Command / STOP safety

The dashboard and Node firmware layer several best-effort protections:

- movement buttons act as holds and send renewals; release, pointer cancellation, focus/page loss, explicit STOP, mode change, or an error ends the hold and requests STOP;
- each held Wi-Fi command freezes its robot base URL, while PIKU 2.1 also freezes the selected transport;
- if the registry changes an endpoint during a hold, the dashboard cancels pending movement, increments its command generation, requests best-effort STOP on the old frozen path, applies the new endpoint, and requires a fresh operator press;
- newest-generation/in-flight guards prevent an older asynchronous response from transferring motion to a changed endpoint;
- a 2.5-second Node-side direct-control session protects provisioning/endpoint mutations while browser-to-robot control is active;
- the Node-owned nRF path renews a 600 ms movement lease and attempts STOP when that lease expires; and
- `POST /api/piku21/stop` clears local movement/lease state before transmitting STOP and formatting the HTTP response.

STOP over a failed link remains best effort. The robots' own command sequencing, leases, and local fail-safes remain essential. A stale or changed endpoint never causes automatic motion transfer.

## M. Algorithm 11 — nRF secondary communication

**Primary:** Wi-Fi/HTTP for dashboard delivery, telemetry, normal robot commands, peer management, and shared-network operation.

**Secondary:** nRF24 for explicitly selected PIKU 2.1 control/diagnostics.

The secondary path uses channel 76, 250 kbps, CRC-16, retry delay/count 5/3, a 250 ms active-movement transmit refresh, and a 600 ms Node controller lease. Generic receive work is eligible every 10 ms, processes at most four packets per pass, and is skipped after important HTTP control activity. An unavailable nRF chip or peer does not stop Wi-Fi services.

There is no automatic Wi-Fi/nRF failover. A recent valid heartbeat or acknowledged valid command can establish current RF reachability; heartbeat freshness is retained as a separate diagnostic.

## N. Algorithm 12 — Failure / recovery

| Condition | Implemented response |
|---|---|
| A robot stops supplying telemetry | its telemetry becomes `STALE`, then `OFFLINE`; the other peer remains independently usable |
| Control requests begin failing | control becomes `DEGRADED`, then `UNREACHABLE` after the implemented evidence threshold |
| One node is not online | `/cps` can show global `DEGRADED`; available nodes and local robot autonomy continue |
| Node V1 STA is unavailable | the `IUB-IRCPS` SoftAP remains available; candidate failure preserves/restores the prior LKG |
| A robot's DHCP address changes | a fresh registration updates the selected endpoint; an active hold is cancelled before switching |
| An endpoint becomes unresolved | polling/control for that endpoint is disabled until valid evidence returns |
| nRF hardware or peer is unavailable | Wi-Fi and HTTP continue; RF attempts report failure rather than claiming failover |
| Browser/controller disappears during nRF motion | the 600 ms Node lease expires and Node attempts STOP |

## O. Simplified pseudocode

### 1. Node V1 startup

```text
start serial
start sensors and initial readings
set safety state to no alarm
start TFT and shared SPI
try to start nRF; continue if unavailable
start SoftAP; load and optionally try STA LKG
initialize telemetry sequence
register HTTP/dashboard routes and start server
```

### 2. Communication-first main loop

```text
service HTTP and resolve peers
enforce nRF movement lease / refresh / STOP
read MQ-2 and flame; update safety
service HTTP and resolve peers again
advance telemetry; maintain Wi-Fi and mDNS
if no important control was just served:
    read DHT
    process up to four eligible nRF packets
    refresh TFT and serial diagnostics when due
yield
```

### 3. Peer registration handling

```text
require a known node_id
parse bounded optional metadata
remote_ip = TCP connection source address
if remote_ip is private and fields are valid:
    store registration endpoint and timestamp
    resolve peer
    return accepted
else:
    reject registration
```

### 4. Peer-health update

```text
on telemetry report:
    record attempt
    if success: record last success and clear error

telemetry state = ONLINE if age <= 3 s
                  STALE  if age <= 8 s
                  OFFLINE otherwise

on control report:
    record attempt, RTT, command, sequence, and transport
    success -> clear failure streak
    failure -> increment failure streak
derive UNKNOWN / REACHABLE / DEGRADED / UNREACHABLE
```

### 5. `/cps` command path

```text
operator presses and holds direction
freeze current endpoint (and PIKU 2.1 transport)
start/renew safety session

if Wi-Fi selected:
    browser sends sequenced command directly to robot
else if explicit PIKU 2.1 nRF selected:
    browser posts to Node V1; Node transmits bounded RF command

on release, cancellation, page loss, or endpoint change:
    cancel pending generations
    request STOP on frozen old path
    require fresh press before more movement
```

### 6. Wi-Fi candidate/LKG logic

```text
submit profile -> hold candidate in RAM and associate
if connected continuously for 3 s:
    persist candidate as new LKG
else if authentication fails or 20 s expires:
    discard candidate
    restore and reconnect old LKG if available

Disconnect -> preserve LKG, suspend retries for this boot
Forget     -> clear LKG, suspend retries
SoftAP     -> remains available throughout
```

## P. Implemented vs planned

### Implemented now

- fixed environmental sensing and server-owned hazard state;
- simultaneous SoftAP + optional DHCP STA operation;
- physically observed shared-hotspot operation;
- embedded `/cps` command center;
- fixed two-peer registry and TCP-source registration;
- centralized, separate telemetry/control health visibility;
- direct browser-to-robot Wi-Fi control;
- Wi-Fi-primary and bounded nRF-secondary architecture;
- integration with PIKU V2.0.1 and PIKU 2.1 Rev A; and
- reported physical PASS of the three-node integration described in [the validation record](docs/STAGE4_COORDINATOR_PHYSICAL_VALIDATION.md).

### Future / planned

- stronger localization and odometry;
- mapping and SLAM;
- camera perception and TinyML/edge AI;
- improved hazard localization;
- autonomous multi-agent mission planning;
- a custom PCB and industrial sensing/calibration work;
- formal instrumented latency, RF, and reliability studies; and
- a later ROS 2 / Raspberry Pi generation.

These planned items are not implemented by the frozen Stage 4 coordinator firmware.
