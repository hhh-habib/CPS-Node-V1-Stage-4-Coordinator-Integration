# CPS Node V1 Stage 4 — Architecture Diagrams

These diagrams describe the frozen software in this repository and the reported final three-node integration. Solid labels identify implemented paths; roadmap items marked **PLANNED** are not current capabilities.

## Diagram A — Node V1 software architecture

```mermaid
flowchart TB
    MAIN["main.cpp<br/>cooperative orchestration"]
    CONFIG["NodeConfig + PinConfig<br/>configuration and GPIO"]
    SENSORS["SensorManager<br/>DHT22, MQ-2, flame"]
    SAFETY["SafetyManager<br/>alarm state"]
    TELEMETRY["TelemetryManager<br/>Node telemetry state"]
    NETWORK["NetworkManager<br/>SoftAP, STA, DHCP, LKG, mDNS"]
    HTTP["PriorityWebServer<br/>bounded HTTP service"]
    COMM["CommunicationManager<br/>routes and control-session guard"]
    LOCALWEB["WebDashboard<br/>local Node dashboard"]
    CPSWEB["CpsDashboardAssets<br/>/cps command center"]
    PEERS["PeerRegistry<br/>identity, endpoint, health"]
    RADIO["RadioManager<br/>bounded nRF24 I/O"]
    PIKU["PikuController<br/>sequence, movement lease, STOP"]
    TFT["DisplayManager<br/>ST7735S TFT"]
    ROBOTS["PIKU robot endpoints"]

    CONFIG -.-> SENSORS
    CONFIG -.-> NETWORK
    CONFIG -.-> RADIO
    CONFIG -.-> TFT
    MAIN --> SENSORS --> SAFETY --> TELEMETRY
    NETWORK <--> COMM
    HTTP --> COMM
    COMM --> LOCALWEB
    COMM --> CPSWEB
    COMM <--> PEERS
    PEERS --> ROBOTS
    TELEMETRY --> COMM
    TELEMETRY --> LOCALWEB
    TELEMETRY --> CPSWEB
    RADIO <--> PIKU <--> COMM
    SENSORS --> TFT
    SAFETY --> TFT
```

There is no separate buzzer firmware module in this build. Environmental alarm truth belongs to `SafetyManager`; the TFT presents it locally and `/cps` can produce an operator-enabled browser audio alarm.

## Diagram B — Communication-first runtime

```mermaid
flowchart TD
    A["1. Bounded HTTP / control service"] --> B["2. Movement lease<br/>refresh or expiry STOP"]
    B --> C["3. Fast MQ-2 and flame sensing<br/>plus safety update"]
    C --> D["4. Second bounded HTTP opportunity"]
    D --> E["5. Telemetry sequencing<br/>and Wi-Fi maintenance"]
    E --> F{"Important control<br/>just serviced?"}
    F -- Yes --> H["Yield"]
    F -- No --> G["6. DHT and bounded background work<br/>nRF receive, TFT, serial"]
    G --> H
    H --> A
```

This is cooperative priority scheduling. It improves the opportunity to service communication and STOP-critical work promptly, but it is not a claim of certified hard-real-time behavior or an instrumented latency guarantee.

## Diagram C — Full three-node CPS architecture

```mermaid
flowchart TB
    NET["realme2pro / local Wi-Fi<br/>PRIMARY transport"]
    CLIENT["Phone or laptop browser"]
    NODE["CPS Node V1<br/>fixed sensing + coordinator"]
    P20["PIKU V2.0.1<br/>mobile CPS agent"]
    P21["PIKU 2.1 Rev A<br/>advanced mobile CPS agent"]
    CPS["/cps dashboard"]
    REG["Peer registry<br/>current endpoints"]
    HEALTH["Telemetry + control health"]

    NET --- CLIENT
    NET --- NODE
    NET --- P20
    NET --- P21
    CLIENT -->|loads| CPS
    NODE -->|hosts| CPS
    NODE --> REG
    NODE --> HEALTH
    P20 -->|registers and exposes telemetry| NODE
    P21 -->|registers and exposes telemetry| NODE
    CPS -->|direct Wi-Fi HTTP control| P20
    CPS -->|direct Wi-Fi HTTP control| P21
    NODE <-->|SECONDARY: explicit nRF24| P21
    P20 --- P20AP["independent SoftAP / STA access"]
    P21 --- P21AP["independent SoftAP / STA access"]
```

Both PIKUs retain local autonomy and their own network/control access. They do not require Node V1 in order to perform their standalone robot functions.

## Diagram D — Standalone vs integrated mode

```mermaid
flowchart LR
    subgraph STANDALONE["PIKU standalone"]
        PIKU1["PIKU mobile agent"] --> ACCESS1["own SoftAP or own STA"]
        PIKU1 --> MODES1["MANUAL / AUTO / local safety"]
        OP1["Operator"] --> ACCESS1
    end

    subgraph INTEGRATED["PIKU + CPS Node V1"]
        PIKU2["PIKU mobile agent"] -->|periodic registration| NODE["CPS Node V1"]
        PIKU2 --> ACCESS2["own SoftAP / STA still available"]
        NODE --> VIEW["/cps visibility<br/>peer health and endpoint"]
        OP2["Operator"] --> VIEW
        VIEW -->|centralized supervision and direct Wi-Fi control| PIKU2
        PIKU2 --> MODES2["MANUAL / AUTO / local safety retained"]
    end
```

Integration adds registration, endpoint management, centralized visibility, and human supervision. It does not remove the robot's independent safety and autonomy.

## Diagram E — Repository relationship

```mermaid
flowchart TB
    NODE["CPS Node V1 Stage 4 Coordinator<br/>fixed sensing + coordinator"]
    P20["PIKU V2.0.1 Stage 3 CPS Integration<br/>mobile CPS agent"]
    P21["PIKU 2.1 Rev A Stage 4 CPS Integration<br/>advanced mobile CPS agent"]
    PLATFORM["IUB-IRCPS platform<br/>reported physically validated<br/>three-node distributed CPS"]

    NODE --> PLATFORM
    P20 --> PLATFORM
    P21 --> PLATFORM
```

Final integration repositories:

- [CPS Node V1 Stage 4 Coordinator Integration](https://github.com/hhh-habib/CPS-Node-V1-Stage-4-Coordinator-Integration)
- [PIKU V2.0.1 Stage 3 CPS Integration](https://github.com/hhh-habib/PIKU-V2.0.1-Stage-3-CPS-Integration)
- [PIKU 2.1 Rev A Stage 4 CPS Integration](https://github.com/hhh-habib/PIKU-2.1-Rev-A-Stage-4-CPS-Integration)

Related foundations:

- [PIKU V2.0.1 Advanced Firmware](https://github.com/hhh-habib/PIKU-V2.0.1-Advanced-Firmware)
- [PIKU 2.1 Rev A Advanced Firmware](https://github.com/hhh-habib/PIKU-2.1-Rev-A-Advanced-Firmware)
- [CPS Node V1 Physical Development](https://github.com/hhh-habib/CPS-Node-V1-Physical-Development)

## Diagram F — CPS research roadmap

```mermaid
flowchart LR
    V1["PIKU V1"] --> V20["PIKU V2.0"]
    V20 --> V201["PIKU V2.0.1"]
    V201 --> NODE["CPS Node V1"]
    NODE --> V21["PIKU 2.1 Rev A"]
    V21 --> INTEGRATION["Stage 3 / Stage 4 integration"]
    INTEGRATION --> CURRENT["CURRENT<br/>reported three-node<br/>distributed CPS physical PASS"]
    CURRENT -.-> LOC["PLANNED<br/>localization + mapping"]
    LOC -.-> VISION["PLANNED<br/>camera + TinyML"]
    VISION -.-> MULTI["PLANNED<br/>multi-agent mission coordination"]
    MULTI -.-> HARDWARE["PLANNED<br/>custom PCB + industrial sensing"]
    HARDWARE -.-> ROS["PLANNED<br/>ROS 2 + SLAM + advanced autonomy"]
```

The current milestone is a reported, physically validated distributed architecture combining fixed sensing, autonomous mobile agents, shared local-network communication, centralized human supervision, and independent local robot autonomy. Planned stages require separate implementation and evidence.
