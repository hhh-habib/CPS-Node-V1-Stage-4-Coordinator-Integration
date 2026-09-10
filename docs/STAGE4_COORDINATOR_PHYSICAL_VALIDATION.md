# CPS Node V1 Stage 4 Coordinator — Physical Baseline Pass

## Scope

This record captures the bounded final physical baseline reported and observed for the Stage 4 coordinator before repository freeze. It supplements the earlier [hardware baseline](../FINAL_HARDWARE_VALIDATION.md) and the later authorized [nRF24 hardware reformation](NODE_V1_NRF24_UPGRADE.md).

The record is deliberately narrower than a complete multi-node integration result.

## Baseline observed

The final Node V1 coordinator session observed:

- ESP32-S3 boot;
- environmental telemetry from the production firmware;
- embedded dashboard operation;
- `IUB-IRCPS` SoftAP operation;
- Node V1 access at the fixed SoftAP address `192.168.10.1`;
- STA association to the `realme2pro` phone hotspot;
- a DHCP-assigned STA address;
- simultaneous AP + STA operation;
- dashboard access through the SoftAP path;
- dashboard access through the active STA address;
- stable communication during the bounded session;
- nRF24 initialization state `READY`;
- no abnormal reboot or crash observed during the session.

The one observed DHCP address is intentionally not recorded as permanent because the hotspot may assign a different address later.

## Evidence boundary

This baseline validates Node V1 boot, local sensing/dashboard behavior, and the stated SoftAP/STA networking path. `READY` establishes successful local nRF24 initialization only; it does not establish robot peer exchange, RF range, automatic failover, or a complete three-node result.

MQ-2 output remains qualitative/relative raw and filtered ADC evidence. No ppm, certified safety, formal RF-range, or instrumented latency-distribution claim is made.

## Pending at the coordinator-freeze milestone

- final PIKU 2.1 periodic registration and bounded CORS compatibility;
- PIKU 2.0.1 dynamic-endpoint compatibility patch;
- final Node V1 + PIKU 2.0.1 + PIKU 2.1 physical integration test;
- long integrated soak with recovery events;
- instrumented HTTP latency and Wi-Fi/nRF measurements;
- end-to-end nRF packet/protocol behavior with the intended PIKU peer.

This list preserves the state at the earlier coordinator-only freeze. The later result below supersedes the first three integration-pending items only. No formal soak, instrumented latency/RF study, or separately evidenced end-to-end nRF characterization is inferred.

## Freeze status

The Node V1 Stage 4 coordinator firmware is frozen as the physically observed SoftAP/STA communication-first baseline for the upcoming REACT demonstration. Later changes require deliberate authorization and, where applicable, renewed physical validation.

## Final integration update — 2026-09-11

### FULL THREE-NODE CPS INTEGRATION — PHYSICAL PASS

The final integration test was reported with this shared local-network architecture:

```text
realme2pro
├── CPS Node V1
├── PIKU V2.0.1
├── PIKU 2.1 Rev A
└── operator phone/laptop
```

The reported physical observations were:

- Node V1 online;
- PIKU V2.0.1 online;
- PIKU 2.1 online;
- both robots registered with Node V1;
- both robot telemetry feeds available through `/cps`;
- PIKU V2.0.1 controlled from `/cps`;
- PIKU 2.1 controlled from `/cps`;
- MANUAL mode tested;
- AUTO mode tested;
- STOP tested;
- both robots retained their own SoftAP/STA control paths;
- all three nodes operated together successfully;
- qualitative responsiveness was reported as very good; and
- no abnormal crash or reboot was observed during the reported integration test.

This result establishes a physically validated distributed three-node cyber-physical robotics architecture combining fixed sensing, autonomous mobile agents, shared local-network communication, centralized human supervision, and independent local robot autonomy.

### Final evidence boundary

The final test did not record instrumented latency distributions, formal RF range, certified reliability, calibrated MQ-2 ppm, industrial safety certification, or a formally timed 20–30 minute soak. “Very good” responsiveness is a qualitative observation, not a measured performance result. The pass does not establish automatic Wi-Fi/nRF failover, which the firmware does not implement.

This documentation update changes the validation status only. The frozen coordinator firmware, networking behavior, `/cps` implementation, peer registry, control timing, nRF behavior, and GPIO assignments are unchanged.
