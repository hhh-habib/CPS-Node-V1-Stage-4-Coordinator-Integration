#include "CpsDashboardAssets.h"

const char CPS_DASHBOARD_HTML[] PROGMEM = R"CPSHTML(<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
  <meta name="theme-color" content="#08111f">
  <title>IUB Intelligent Robotics &amp; Cyber-Physical System</title>
  <link rel="stylesheet" href="/cps.css">
</head>
<body>
  <header class="topbar">
    <div>
      <p class="eyebrow">IUB-IRCPS</p>
      <h1>IUB Intelligent Robotics &amp; Cyber-Physical System</h1>
      <p class="subtitle">Integrated CPS Command Center</p>
    </div>
    <div id="global-status" class="badge degraded">DEGRADED</div>
  </header>

  <main>
    <section class="global-panel" aria-labelledby="global-heading">
      <div class="section-heading">
        <div>
          <p class="eyebrow">SHARED AWARENESS</p>
          <h2 id="global-heading">Global CPS Event / Hazard</h2>
        </div>
        <span id="global-summary">Waiting for node telemetry</span>
      </div>
      <div id="hazard-list" class="hazard-list" aria-live="polite"></div>
      <div id="audio-alarm-panel" class="audio-alarm-panel normal" aria-live="polite">
        <div class="audio-alarm-copy">
          <strong id="audio-alarm-title">WEB HAZARD ALARM READY</strong>
          <span id="audio-alarm-source">Source: --</span>
          <span id="audio-alarm-event">Event: no active meaningful hazard</span>
          <span id="audio-alarm-severity">Severity: --</span>
        </div>
        <div class="audio-alarm-controls">
          <b id="sound-status">SOUND: MUTED</b>
          <button id="sound-toggle" type="button">ENABLE SOUND</button>
          <button id="alarm-silence" type="button" hidden>ACK / SILENCE</button>
        </div>
      </div>
    </section>

    <div class="node-grid">
      <section class="node-card" aria-labelledby="node1-title">
        <div class="card-head">
          <div><p class="eyebrow">NODE 1</p><h2 id="node1-title">CPS NODE V1</h2></div>
          <span id="node-status" class="badge offline">OFFLINE</span>
        </div>
        <p id="node-freshness" class="freshness">No telemetry yet</p>
        <div class="values">
          <div><span>Temperature</span><strong id="node-temp">--</strong></div>
          <div><span>Humidity</span><strong id="node-humidity">--</strong></div>
          <div><span>MQ-2 state</span><strong id="node-gas-state">--</strong></div>
          <div><span>MQ-2 raw / filtered</span><strong id="node-gas-values">--</strong></div>
          <div><span>Flame</span><strong id="node-flame">--</strong></div>
          <div><span>System hazard</span><strong id="node-hazard">--</strong></div>
          <div><span>nRF hardware</span><strong id="node-radio">--</strong></div>
          <div><span>PIKU 2.1 RF peer</span><strong id="node-peer">--</strong></div>
          <div><span>Heartbeat</span><strong id="node-heartbeat">--</strong></div>
          <div><span>Last RF ACK</span><strong id="node-ack">--</strong></div>
        </div>
        <p id="node-error" class="inline-status" aria-live="polite"></p>
      </section>

      <section class="node-card" aria-labelledby="p20-title">
        <div class="card-head">
          <div><p class="eyebrow">NODE 2</p><h2 id="p20-title">PIKU 2.0.1</h2></div>
          <span id="p20-status" class="badge offline">OFFLINE</span>
        </div>
        <p id="p20-freshness" class="freshness">No telemetry yet</p>
        <div class="values">
          <div><span>Mode</span><strong id="p20-mode">--</strong></div>
          <div><span>Movement</span><strong id="p20-movement">--</strong></div>
          <div><span>Safety</span><strong id="p20-safety">--</strong></div>
          <div><span>Obstacle / source</span><strong id="p20-obstacle">--</strong></div>
          <div><span>Ultrasonic</span><strong id="p20-ultrasonic">--</strong></div>
          <div><span>Radar orientation</span><strong id="p20-radar">--</strong></div>
          <div><span>Temperature / humidity</span><strong id="p20-environment">--</strong></div>
          <div><span>MQ-2 raw / filtered</span><strong id="p20-gas">--</strong></div>
          <div><span>Flame</span><strong id="p20-flame">--</strong></div>
          <div><span>Navigation</span><strong id="p20-navigation">--</strong></div>
        </div>
        <div class="control-block">
          <p class="control-label">Wi-Fi direct control</p>
          <div class="mode-row">
            <button id="p20-manual" class="mode-button" type="button">MANUAL</button>
            <button id="p20-auto" class="mode-button" type="button">AUTO</button>
          </div>
          <div class="dpad" aria-label="PIKU 2.0.1 movement controls">
            <button class="move up" data-p20-move="FORWARD" type="button">FORWARD</button>
            <button class="move left" data-p20-move="LEFT" type="button">LEFT</button>
            <button id="p20-stop" class="stop" type="button">STOP</button>
            <button class="move right" data-p20-move="RIGHT" type="button">RIGHT</button>
            <button class="move down" data-p20-move="BACKWARD" type="button">BACKWARD</button>
          </div>
          <p id="p20-control-status" class="inline-status" aria-live="polite">Waiting for command sequence</p>
        </div>
        <p id="p20-error" class="inline-status" aria-live="polite"></p>
      </section>

      <section class="node-card" aria-labelledby="p21-title">
        <div class="card-head">
          <div><p class="eyebrow">NODE 3</p><h2 id="p21-title">PIKU 2.1 REV A</h2></div>
          <span id="p21-status" class="badge offline">OFFLINE</span>
        </div>
        <p id="p21-freshness" class="freshness">No telemetry yet</p>
        <div class="selector-block">
          <p class="control-label">Mode</p>
          <div class="mode-row">
            <button id="p21-manual" class="mode-button" type="button">MANUAL</button>
            <button id="p21-auto" class="mode-button" type="button">AUTO</button>
          </div>
          <p class="control-label">Control link</p>
          <div class="mode-row">
            <button id="p21-link-wifi" class="mode-button active" type="button">Wi-Fi</button>
            <button id="p21-link-nrf" class="mode-button" type="button">nRF24</button>
          </div>
          <p id="p21-control-path" class="path-state">SELECTED: Wi-Fi DIRECT</p>
          <p id="p21-link-advisory" class="inline-status">Manual fallback selection; no automatic failover</p>
        </div>
        <div class="values">
          <div><span>Mode</span><strong id="p21-mode">--</strong></div>
          <div><span>Movement</span><strong id="p21-movement">--</strong></div>
          <div><span>Safety</span><strong id="p21-safety">--</strong></div>
          <div><span>Obstacle / navigation</span><strong id="p21-navigation">--</strong></div>
          <div><span>Ultrasonic / IR</span><strong id="p21-obstacles">--</strong></div>
          <div><span>Temperature / humidity</span><strong id="p21-environment">--</strong></div>
          <div><span>MQ-2 state / values</span><strong id="p21-gas">--</strong></div>
          <div><span>Flame</span><strong id="p21-flame">--</strong></div>
          <div><span>IMU / motion</span><strong id="p21-imu">--</strong></div>
          <div><span>Roll / pitch</span><strong id="p21-tilt">--</strong></div>
          <div><span>Wi-Fi telemetry / control</span><strong id="p21-wifi-health">TELEMETRY OFFLINE / CONTROL UNKNOWN</strong></div>
          <div><span>RF peer reachable</span><strong id="p21-radio-peer">--</strong></div>
          <div><span>Heartbeat freshness</span><strong id="p21-heartbeat">--</strong></div>
          <div><span>Node RF ACK</span><strong id="p21-rf-ack">--</strong></div>
          <div><span>Active RF movement</span><strong id="p21-rf-movement">--</strong></div>
          <div><span>Controller lease</span><strong id="p21-lease">--</strong></div>
        </div>
        <div class="control-block">
          <p id="p21-control-label" class="control-label">Wi-Fi direct movement</p>
          <div class="dpad" aria-label="PIKU 2.1 movement controls">
            <button class="move up" data-p21-move="FORWARD" type="button">FORWARD</button>
            <button class="move left" data-p21-move="LEFT" type="button">LEFT</button>
            <button id="p21-stop" class="stop" type="button">STOP</button>
            <button class="move right" data-p21-move="RIGHT" type="button">RIGHT</button>
            <button class="move down" data-p21-move="BACKWARD" type="button">BACKWARD</button>
          </div>
          <label class="speed-row" for="p21-speed"><span id="p21-speed-label">Wi-Fi speed</span><strong id="p21-speed-value">70%</strong></label>
          <input id="p21-speed" type="range" min="0" max="100" value="70" aria-label="PIKU 2.1 speed percent">
          <p id="p21-control-status" class="inline-status" aria-live="polite">Waiting for live MANUAL telemetry</p>
        </div>
        <p id="p21-error" class="inline-status" aria-live="polite"></p>
      </section>
    </div>

    <section class="summary-card" aria-labelledby="comm-title">
      <div class="section-heading"><div><p class="eyebrow">ARCHITECTURE</p><h2 id="comm-title">Communication Summary</h2></div></div>
      <div class="network-map">
        <div><span>IUB-IRCPS Wi-Fi</span><strong>CPS Node V1</strong><code>192.168.10.1</code><b id="comm-node">OFFLINE</b></div>
        <div><span>IUB-IRCPS Wi-Fi</span><strong>PIKU 2.0.1</strong><code id="p20-endpoint-ip">192.168.10.21</code><b id="comm-p20">OFFLINE</b></div>
        <div><span>IUB-IRCPS Wi-Fi</span><strong>PIKU 2.1 Rev A</strong><code id="p21-endpoint-ip">192.168.10.22</code><b id="comm-p21">OFFLINE</b></div>
      </div>
      <div class="peer-diagnostics">
        <div class="peer-detail">
          <strong>PIKU 2.0.1 COMMUNICATION</strong>
          <span id="p20-endpoint-detail">Wi-Fi 192.168.10.21 | LEGACY</span>
          <span id="p20-health-detail">Telemetry OFFLINE | Control UNKNOWN</span>
          <span id="p20-control-detail">Transport Wi-Fi | RTT -- | Error --</span>
          <div class="endpoint-tools"><input id="p20-manual-ip" maxlength="15" inputmode="decimal" placeholder="Private IPv4"><button id="p20-override-set" type="button">SET IP</button><button id="p20-override-clear" type="button">CLEAR</button></div>
        </div>
        <div class="peer-detail">
          <strong>PIKU 2.1 COMMUNICATION</strong>
          <span id="p21-endpoint-detail">Wi-Fi 192.168.10.22 | LEGACY</span>
          <span id="p21-health-detail">Telemetry OFFLINE | Control UNKNOWN</span>
          <span id="p21-control-detail">Transport Wi-Fi | nRF unknown | RTT -- | Error --</span>
          <div class="endpoint-tools"><input id="p21-manual-ip" maxlength="15" inputmode="decimal" placeholder="Private IPv4"><button id="p21-override-set" type="button">SET IP</button><button id="p21-override-clear" type="button">CLEAR</button></div>
        </div>
      </div>
      <div class="rf-summary">
        <strong>nRF24: Node V1 &harr; PIKU 2.1</strong>
        <span id="comm-rf">Reachability unknown | heartbeat unknown | ACK unknown</span>
        <strong id="comm-p21-link">PIKU 2.1 SELECTED CONTROL LINK: Wi-Fi DIRECT</strong>
      </div>
      <nav class="fallback" aria-label="Standalone dashboard links">
        <a href="http://192.168.10.1/" target="_blank" rel="noopener">OPEN NODE V1</a>
        <a id="p20-open" href="http://192.168.10.21/" target="_blank" rel="noopener">OPEN PIKU 2.0.1</a>
        <a id="p21-open" href="http://192.168.10.22/" target="_blank" rel="noopener">OPEN PIKU 2.1</a>
      </nav>
    </section>
  </main>
  <script src="/cps.js" defer></script>
</body>
</html>)CPSHTML";

const char CPS_DASHBOARD_CSS[] PROGMEM = R"CPSCSS(:root {
  color-scheme: dark;
  --bg: #08111f;
  --panel: #101d30;
  --panel-2: #152640;
  --line: #294260;
  --text: #eef6ff;
  --muted: #9eb2c9;
  --accent: #30c7f2;
  --ok: #35d07f;
  --warn: #ffbd3e;
  --critical: #ff5263;
  --offline: #718096;
}
* { box-sizing: border-box; }
html { background: var(--bg); }
body { margin: 0; min-height: 100vh; font-family: system-ui, -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif; background: radial-gradient(circle at 50% 0, #132947 0, var(--bg) 38rem); color: var(--text); }
button, input { font: inherit; }
.topbar { display: flex; justify-content: space-between; gap: 1rem; align-items: flex-start; padding: 1.15rem max(1rem, env(safe-area-inset-right)) .9rem max(1rem, env(safe-area-inset-left)); border-bottom: 1px solid var(--line); background: rgba(8,17,31,.92); }
h1 { margin: .16rem 0 .18rem; max-width: 52rem; font-size: clamp(1.25rem, 5.5vw, 2rem); line-height: 1.12; }
h2 { margin: .08rem 0; font-size: 1.04rem; }
.eyebrow { margin: 0; color: var(--accent); font-size: .68rem; font-weight: 800; letter-spacing: .13em; }
.subtitle, .freshness, .inline-status { margin: .25rem 0 0; color: var(--muted); font-size: .78rem; }
main { width: min(1180px, 100%); margin: 0 auto; padding: .8rem max(.7rem, env(safe-area-inset-right)) calc(1.4rem + env(safe-area-inset-bottom)) max(.7rem, env(safe-area-inset-left)); }
.global-panel, .node-card, .summary-card { border: 1px solid var(--line); border-radius: 14px; background: rgba(16,29,48,.96); box-shadow: 0 9px 28px rgba(0,0,0,.2); }
.global-panel, .summary-card { padding: .9rem; }
.node-grid { display: grid; gap: .75rem; margin: .75rem 0; }
.node-card { padding: .85rem; min-width: 0; }
.card-head, .section-heading { display: flex; justify-content: space-between; align-items: flex-start; gap: .7rem; }
.section-heading > span { color: var(--muted); font-size: .75rem; text-align: right; }
.badge { flex: 0 0 auto; display: inline-flex; align-items: center; justify-content: center; min-height: 2rem; padding: .34rem .62rem; border: 1px solid currentColor; border-radius: 999px; font-size: .72rem; font-weight: 900; letter-spacing: .06em; }
.badge.online, .badge.normal { color: var(--ok); background: rgba(53,208,127,.1); }
.badge.stale, .badge.warning { color: var(--warn); background: rgba(255,189,62,.1); }
.badge.offline, .badge.degraded { color: #a9b8c9; background: rgba(113,128,150,.14); }
.badge.critical { color: var(--critical); background: rgba(255,82,99,.12); }
.values { display: grid; grid-template-columns: repeat(2, minmax(0,1fr)); gap: 1px; margin-top: .65rem; overflow: hidden; border: 1px solid var(--line); border-radius: 10px; background: var(--line); }
.values > div { min-width: 0; padding: .52rem .58rem; background: var(--panel-2); }
.values span { display: block; margin-bottom: .14rem; color: var(--muted); font-size: .68rem; }
.values strong { display: block; overflow-wrap: anywhere; font-size: .84rem; line-height: 1.25; }
.hazard-list { display: grid; gap: .5rem; margin-top: .65rem; }
.hazard { display: grid; grid-template-columns: 1fr auto; gap: .3rem .7rem; padding: .62rem .7rem; border-left: 4px solid var(--warn); border-radius: 8px; background: var(--panel-2); }
.hazard.critical { border-left-color: var(--critical); }
.hazard.normal { border-left-color: var(--ok); }
.hazard strong { font-size: .84rem; }
.hazard span { color: var(--muted); font-size: .7rem; }
.hazard .severity { color: var(--warn); font-weight: 900; }
.hazard.critical .severity { color: var(--critical); }
.audio-alarm-panel { display: grid; gap: .65rem; margin-top: .7rem; padding: .68rem; border: 1px solid var(--line); border-left: 4px solid var(--ok); border-radius: 9px; background: rgba(8,17,31,.46); }
.audio-alarm-panel.warning { border-left-color: var(--warn); }
.audio-alarm-panel.critical { border-left-color: var(--critical); }
.audio-alarm-copy { display: grid; gap: .12rem; }
.audio-alarm-copy strong { color: var(--text); font-size: .82rem; }
.audio-alarm-copy span { color: var(--muted); font-size: .72rem; }
.audio-alarm-controls { display: grid; grid-template-columns: 1fr auto auto; gap: .42rem; align-items: center; }
.audio-alarm-controls b { color: var(--muted); font-size: .7rem; letter-spacing: .04em; }
.audio-alarm-controls button { min-height: 2.45rem; padding: .4rem .65rem; border: 1px solid #416486; border-radius: 8px; color: var(--text); background: #19334f; font-size: .72rem; font-weight: 850; }
#alarm-silence { border-color: #ff7180; background: #7d2635; }
[hidden] { display: none !important; }
.control-block { margin-top: .75rem; padding-top: .7rem; border-top: 1px solid var(--line); }
.selector-block { margin-top: .7rem; padding: .65rem; border: 1px solid var(--line); border-radius: 10px; background: rgba(8,17,31,.35); }
.control-label { margin: 0 0 .5rem; color: var(--accent); font-size: .72rem; font-weight: 800; text-transform: uppercase; }
.selector-block .control-label:not(:first-child) { margin-top: .6rem; }
.path-state { margin: .6rem 0 0; color: var(--text); font-size: .78rem; font-weight: 900; letter-spacing: .025em; }
.mode-row { display: grid; grid-template-columns: 1fr 1fr; gap: .45rem; margin-bottom: .55rem; }
.mode-button, .move, .stop { min-height: 3.25rem; border: 1px solid #416486; border-radius: 10px; color: var(--text); background: #19334f; font-weight: 850; touch-action: none; user-select: none; -webkit-user-select: none; -webkit-touch-callout: none; }
.mode-button { min-height: 2.7rem; }
.mode-button.active { border-color: var(--accent); background: #15516b; }
.move:active, .move.held, .mode-button:active { transform: translateY(1px); background: #1d5c78; }
.move:disabled, .mode-button:disabled { opacity: .42; }
#p21-manual:disabled, #p21-auto:disabled, #p21-link-wifi:disabled, #p21-link-nrf:disabled, [data-p21-move]:disabled { opacity: .72; color: #d6e2ef; border-color: #526b86; background: #172a40; }
.dpad { display: grid; grid-template-columns: repeat(3, minmax(0,1fr)); grid-template-areas: ". up ." "left stop right" ". down ."; gap: .42rem; }
.dpad .up { grid-area: up; }
.dpad .left { grid-area: left; }
.dpad .right { grid-area: right; }
.dpad .down { grid-area: down; }
.dpad .stop { grid-area: stop; border-color: #ff7180; background: #b91f35; font-size: 1.03rem; box-shadow: 0 0 0 2px rgba(255,82,99,.12); }
.dpad .stop:active, .dpad .stop.held { background: #e12741; transform: translateY(1px); }
.speed-row { display: flex; justify-content: space-between; margin: .75rem 0 .25rem; color: var(--muted); font-size: .78rem; }
.speed-row strong { color: var(--text); }
input[type=range] { width: 100%; height: 2.5rem; margin: 0; accent-color: var(--accent); touch-action: pan-y; }
input[type=range]:disabled { opacity: .4; }
#p21-speed:disabled { opacity: .7; }
.inline-status.error { color: var(--critical); }
.inline-status.ok { color: var(--ok); }
.inline-status.warning { color: var(--warn); }
.network-map { display: grid; gap: .45rem; margin-top: .7rem; }
.network-map > div { display: grid; grid-template-columns: 1fr 1.2fr auto; gap: .25rem .5rem; align-items: center; padding: .55rem .6rem; border-radius: 8px; background: var(--panel-2); }
.network-map span, .network-map code { color: var(--muted); font-size: .69rem; }
.network-map b { grid-column: 1 / -1; color: var(--muted); font-size: .67rem; }
.peer-diagnostics { display: grid; gap: .55rem; margin-top: .6rem; }
.peer-detail { display: grid; gap: .25rem; padding: .65rem; border: 1px solid var(--line); border-radius: 8px; background: rgba(8,17,31,.5); }
.peer-detail span { color: var(--muted); font-size: .72rem; overflow-wrap: anywhere; }
.endpoint-tools { display: grid; grid-template-columns: minmax(7.5rem,1fr) auto auto; gap: .35rem; margin-top: .25rem; }
.endpoint-tools input, .endpoint-tools button { min-height: 2.2rem; border: 1px solid var(--line); border-radius: 7px; background: var(--panel-2); color: var(--text); padding: .4rem .5rem; }
.endpoint-tools button { color: var(--accent); font-size: .68rem; font-weight: 800; }
.rf-summary { display: grid; gap: .2rem; margin-top: .55rem; padding: .65rem; border: 1px solid var(--line); border-radius: 8px; }
.rf-summary span { color: var(--muted); font-size: .75rem; }
.fallback { display: grid; grid-template-columns: 1fr; gap: .4rem; margin-top: .7rem; }
.fallback a { padding: .65rem; border: 1px solid var(--line); border-radius: 8px; color: var(--accent); font-size: .72rem; font-weight: 800; text-align: center; text-decoration: none; }
@media (min-width: 680px) {
  .node-grid { grid-template-columns: repeat(2, minmax(0,1fr)); }
  .node-card:first-child { grid-column: 1 / -1; }
  .fallback { grid-template-columns: repeat(3,1fr); }
  .network-map { grid-template-columns: repeat(3,1fr); }
  .network-map > div { grid-template-columns: 1fr; }
  .peer-diagnostics { grid-template-columns: repeat(2,1fr); }
}
@media (min-width: 1050px) {
  .node-grid { grid-template-columns: repeat(3,minmax(0,1fr)); align-items: start; }
  .node-card:first-child { grid-column: auto; }
}
@media (max-width: 480px) {
  .audio-alarm-controls { grid-template-columns: 1fr 1fr; }
  .audio-alarm-controls b { grid-column: 1 / -1; }
}
@media (prefers-reduced-motion: reduce) { * { scroll-behavior: auto !important; } }
)CPSCSS";

const char CPS_DASHBOARD_JS[] PROGMEM = R"CPSJS((() => {
  "use strict";

  const NORMAL_POLL_MS = 1000;
  const MOVING_POLL_MS = 1500;
  const TELEMETRY_TIMEOUT_MS = 1800;
  const CONTROL_TIMEOUT_MS = 1200;
  const ONLINE_MS = 3000;
  const OFFLINE_MS = 8000;
  const P20_HOLD_MS = 250;
  const P21_HOLD_MS = 200;
  const SPEED_THROTTLE_MS = 150;
  const P20_LEGACY_BASE = "http://192.168.10.21";
  const P21_LEGACY_BASE = "http://192.168.10.22";
  const PEER_POLL_MS = 5000;
  const PEER_TIMEOUT_MS = 1200;
  const peerEndpoints = {
    p20: { nodeId: "PIKU_2_0_1", base: P20_LEGACY_BASE, source: "LEGACY", available: true, registry: null },
    p21: { nodeId: "PIKU_2_1_REV_A", base: P21_LEGACY_BASE, source: "LEGACY", available: true, registry: null }
  };
  const $ = (id) => document.getElementById(id);

  const sources = {
    node: { url: "/api/telemetry", phase: 0, lastGood: null, lastSuccess: 0, inFlight: false, timer: 0, error: "" },
    p20: { url: peerEndpoints.p20.base + "/data", phase: 300, lastGood: null, lastSuccess: 0, inFlight: false, timer: 0, error: "" },
    p21: { url: peerEndpoints.p21.base + "/data", phase: 600, lastGood: null, lastSuccess: 0, inFlight: false, timer: 0, error: "" }
  };
  let peerPollInFlight = false;
  const healthReportAt = { p20: { telemetry: 0, control: 0 }, p21: { telemetry: 0, control: 0 } };

  function text(id, value) {
    const target = $(id);
    const next = value === null || value === undefined || value === "" ? "--" : String(value);
    if (target && target.textContent !== next) target.textContent = next;
  }

  function statusFor(source, now = Date.now()) {
    if (!source.lastSuccess) return "OFFLINE";
    const age = now - source.lastSuccess;
    if (age <= ONLINE_MS) return "ONLINE";
    return age <= OFFLINE_MS ? "STALE" : "OFFLINE";
  }

  function ageLabel(ms) {
    if (!Number.isFinite(ms)) return "unknown age";
    if (ms < 1000) return Math.max(0, Math.round(ms)) + " ms ago";
    return (ms / 1000).toFixed(ms < 10000 ? 1 : 0) + " s ago";
  }

  function setBadge(id, status) {
    const target = $(id);
    if (!target) return;
    const klass = status.toLowerCase();
    if (target.textContent !== status) target.textContent = status;
    if (target.className !== "badge " + klass) target.className = "badge " + klass;
  }

  function finite(value) { return typeof value === "number" && Number.isFinite(value); }
  function fixed(value, suffix, decimals = 1) { return finite(value) ? value.toFixed(decimals) + suffix : "--"; }
  function yesNo(value, yes = "YES", no = "NO") { return value === true ? yes : value === false ? no : "--"; }
  function pair(a, b) { return a + " / " + b; }
  function boolState(value, active, clear) { return value === true ? active : value === false ? clear : "--"; }

  async function fetchTelemetryJson(url) {
    const controller = new AbortController();
    const timer = setTimeout(() => controller.abort(), TELEMETRY_TIMEOUT_MS);
    try {
      const response = await fetch(url, { method: "GET", signal: controller.signal, cache: "no-store" });
      if (!response.ok) throw new Error("HTTP " + response.status);
      const data = await response.json();
      if (!data || typeof data !== "object" || Array.isArray(data)) throw new Error("Malformed JSON");
      return data;
    } finally {
      clearTimeout(timer);
    }
  }

  async function pollOne(key) {
    const source = sources[key];
    if (source.inFlight) return;
    if (key !== "node" && !peerEndpoints[key].available) {
      source.error = "endpoint unresolved";
      renderSource(key);
      renderSystemState();
      schedulePoll(key, telemetryInterval());
      return;
    }
    const started = Date.now();
    const requestUrl = source.url;
    source.inFlight = true;
    try {
      const data = await fetchTelemetryJson(requestUrl);
      if (source.url !== requestUrl) return;
      source.lastGood = data;
      source.lastSuccess = Date.now();
      source.error = "";
      if (key === "p20" || key === "p21") reportPeerHealth(key, "telemetry", true);
      if (key === "p20") syncP20Sequence(data.commandSequence);
      if (key === "p21") {
        syncP21Sequence(data.commandSequence);
        confirmP21Mode(data.mode, source.lastSuccess);
      }
      renderSource(key);
    } catch (error) {
      if (source.url !== requestUrl) return;
      source.error = error && error.name === "AbortError" ? "telemetry timed out" : (error.message || "request failed");
      if (key === "p20" || key === "p21") reportPeerHealth(key, "telemetry", false, { error: source.error });
      renderSource(key);
    } finally {
      source.inFlight = false;
      renderSystemState();
      const interval = telemetryInterval();
      schedulePoll(key, Math.max(100, interval - (Date.now() - started)));
    }
  }

  function telemetryInterval() {
    return p20HeldDirection || p21HeldDirection ? MOVING_POLL_MS : NORMAL_POLL_MS;
  }

  function schedulePoll(key, delay) {
    const source = sources[key];
    if (source.timer) clearTimeout(source.timer);
    source.timer = window.setTimeout(() => {
      source.timer = 0;
      pollOne(key);
    }, delay);
  }

  function startTelemetryPolling() {
    Object.keys(sources).forEach((key) => schedulePoll(key, sources[key].phase));
  }

  function renderFreshness(key) {
    const source = sources[key];
    const status = statusFor(source);
    setBadge(key + "-status", status);
    text("comm-" + key, status);
    text(key + "-freshness", source.lastSuccess ? "Last good telemetry " + ageLabel(Date.now() - source.lastSuccess) : "No telemetry yet");
    const error = $(key + "-error");
    if (error) {
      const message = source.error ? "Latest poll: " + source.error + ". Last good values retained." : "";
      if (error.textContent !== message) error.textContent = message;
      error.className = source.error ? "inline-status error" : "inline-status";
    }
    if (key === "p20") updateP20ControlAvailability();
    if (key === "p21") renderP21ControlState();
  }

  function renderNode(data) {
    if (!data) return;
    const env = data.environment || {};
    const valid = env.validity || {};
    const radio = data.nrf24 || {};
    const control = radio.piku21_control || {};
    const alarm = data.alarm || {};
    text("node-temp", valid.temperature === false ? "INVALID" : fixed(env.temperature_c, " C"));
    text("node-humidity", valid.humidity === false ? "INVALID" : fixed(env.humidity_pct, "%"));
    text("node-gas-state", env.mq2_warming_up ? "WARMING UP" : (valid.gas === false ? "INVALID" : "READY"));
    text("node-gas-values", pair(finite(env.gas_raw) ? env.gas_raw : "--", finite(env.gas_filtered) ? env.gas_filtered : "--"));
    text("node-flame", valid.flame === false ? "INVALID" : boolState(env.flame, "DETECTED", "CLEAR"));
    text("node-hazard", alarm.state || (alarm.active ? "ALARM" : "CLEAR"));
    text("node-radio", radio.hardware || "--");
    text("node-peer", radio.peer_reachable === true ? "ONLINE" : radio.peer_reachable === false ? "OFFLINE" : (radio.peer || "--"));
    const heartbeat = radio.heartbeat_state || (radio.heartbeat_fresh === true ? "FRESH" : radio.heartbeat_fresh === false ? "STALE" : "--");
    text("node-heartbeat", heartbeat + (finite(radio.last_heartbeat_age_ms) ? " (" + ageLabel(radio.last_heartbeat_age_ms) + ")" : ""));
    text("node-ack", yesNo(radio.last_rf_ack, "SUCCESS", "FAILED"));
    const peerPrefix = statusFor(sources.node) === "ONLINE" ? "" : "LAST KNOWN ";
    text("p21-radio-peer", peerPrefix + (radio.peer_reachable === true ? "REACHABLE" : radio.peer_reachable === false ? "UNAVAILABLE" : "UNKNOWN"));
    text("p21-heartbeat", heartbeat);
    text("p21-rf-ack", yesNo(control.last_rf_ack, "SUCCESS", "FAILED"));
    text("p21-rf-movement", control.active_movement || "--");
    const lease = control.controller_lease_state || (control.controller_lease_active ? "ACTIVE" : "INACTIVE");
    text("p21-lease", lease + (finite(control.controller_lease_remaining_ms) ? " (" + control.controller_lease_remaining_ms + " ms)" : ""));
    const rfReachable = radio.peer_reachable === true ? "Reachable" : radio.peer_reachable === false ? "Unavailable" : "Unknown";
    text("comm-rf", rfReachable + " | heartbeat " + heartbeat.toLowerCase() + " | ACK " + yesNo(radio.last_rf_ack, "success", "failed").toLowerCase());
    renderP21ControlState();
  }

  function renderP20(data) {
    if (!data) return;
    text("p20-mode", data.mode || "--");
    text("p20-movement", data.motorState || "--");
    text("p20-safety", pair(data.safetyState || "--", data.alarmReason || "--"));
    const obstacle = data.nearObstacleHazard === true || data.irObstacleDetected === true;
    text("p20-obstacle", boolState(obstacle, "DETECTED", "CLEAR") + (data.nearObstacleSource && data.nearObstacleSource !== "NONE" ? " / " + data.nearObstacleSource : ""));
    text("p20-ultrasonic", data.distanceValid === false ? "INVALID" : fixed(data.distance, " cm") + " / " + (data.ultrasonicState || "--"));
    text("p20-radar", (data.scanOrientation || "--") + (finite(data.servoAngle) ? " / " + data.servoAngle + " deg" : ""));
    text("p20-environment", pair(fixed(data.temperature, " C"), fixed(data.humidity, "%")));
    text("p20-gas", (data.mq2Warmup ? "WARMING / " : (data.gasStatus || "--") + " / ") + pair(finite(data.gasValue) ? data.gasValue : "--", finite(data.gasFilteredValue) ? data.gasFilteredValue : "--"));
    text("p20-flame", boolState(data.flameDetected, "DETECTED", "CLEAR"));
    text("p20-navigation", data.navigationDecision || "--");
    const manual = data.mode === "MANUAL";
    $("p20-manual").classList.toggle("active", manual);
    $("p20-auto").classList.toggle("active", data.mode === "AUTO");
    updateP20ControlAvailability();
    if (!manual && p20HeldDirection) {
      p20Generation += 1;
      clearP20MotionState();
      controlMessage("p20", "Direction hold cancelled: mode is not MANUAL", false);
    }
  }

  function renderP21(data) {
    if (!data) return;
    const imu = data.imu || {};
    const ir = [data.left_obstacle === true ? "LEFT" : "", data.right_obstacle === true ? "RIGHT" : ""].filter(Boolean).join("+") || "CLEAR";
    text("p21-movement", data.motorState || "--");
    text("p21-safety", pair(data.safetyState || "--", data.alarmReason || "--"));
    text("p21-navigation", data.navigationDecision || data.obstacleDecision || "--");
    text("p21-obstacles", (data.distanceValid === false ? "ULTRASONIC INVALID" : fixed(data.distance, " cm")) + " / IR " + ir);
    text("p21-environment", pair(data.temperature_valid === false ? "INVALID" : fixed(data.temperature, " C"), data.humidity_valid === false ? "INVALID" : fixed(data.humidity, "%")));
    text("p21-gas", (data.mq2Warmup ? "WARMING" : (data.gasStatus || "--")) + " / " + pair(finite(data.gasValue) ? data.gasValue : "--", finite(data.gasFilteredValue) ? data.gasFilteredValue : "--"));
    text("p21-flame", boolState(data.flameDetected, "DETECTED", "CLEAR"));
    text("p21-imu", (imu.initialized ? (imu.healthy === false ? "FAULT" : "READY") : "NOT READY") + " / " + (imu.motion || "--"));
    text("p21-tilt", pair(fixed(imu.roll, " deg"), fixed(imu.pitch, " deg")));
    if (finite(data.speed_percent) && !p21SpeedEditing) {
      $("p21-speed").value = String(data.speed_percent);
      text("p21-speed-value", data.speed_percent + "%");
      p21PendingSpeed = data.speed_percent;
    }
    renderP21ControlState();
    if (lastConfirmedPiku21Mode !== "MANUAL" && p21HeldDirection) {
      p21Generation += 1;
      clearP21MotionState();
      controlMessage("p21", "Direction hold cancelled: mode is not MANUAL", false);
    }
  }

  function renderSource(key) {
    renderFreshness(key);
    if (key === "node") renderNode(sources.node.lastGood);
    if (key === "p20") renderP20(sources.p20.lastGood);
    if (key === "p21") renderP21(sources.p21.lastGood);
  }

  const hazardNames = {
    FLAME: "FLAME DETECTED",
    HIGH_GAS: "AIR QUALITY RISK",
    GAS_HIGH: "AIR QUALITY RISK",
    GAS_CAUTION: "AIR QUALITY CAUTION",
    HIGH_TEMPERATURE: "CRITICAL ENVIRONMENT",
    TEMP_HIGH: "CRITICAL ENVIRONMENT",
    TEMP_WARN: "ENVIRONMENT WARNING",
    NEAR_OBSTACLE: "OBSTACLE / ROBOT SAFETY",
    IR_OBSTACLE: "IR OBSTACLE",
    BOTH_IR_OBSTACLES: "BOTH IR OBSTACLES",
    LEFT_IR_OBSTACLE: "LEFT IR OBSTACLE",
    RIGHT_IR_OBSTACLE: "RIGHT IR OBSTACLE",
    ULTRASONIC_WARNING: "ULTRASONIC WARNING"
  };

  function hazardsForNode() {
    const data = sources.node.lastGood;
    if (!data || !data.alarm || data.alarm.active !== true) return [];
    const causes = Array.isArray(data.alarm.causes) ? data.alarm.causes : [];
    return causes.map((cause) => ({ source: "CPS_NODE_V1", event: hazardNames[cause] || cause, severity: cause === "FLAME" || cause === "HIGH_TEMPERATURE" ? "CRITICAL" : "WARNING", observed: sources.node.lastSuccess, state: statusFor(sources.node) }));
  }

  function hazardsForRobot(key, label) {
    const source = sources[key];
    const data = source.lastGood;
    if (!data) return [];
    const reason = data.alarmReason;
    if (!reason || reason === "NONE" || data.safetyState === "SAFE") return [];
    return [{ source: label, event: hazardNames[reason] || reason.replaceAll("_", " "), severity: data.safetyState === "CRITICAL" ? "CRITICAL" : "WARNING", observed: source.lastSuccess, state: statusFor(source) }];
  }

  let latestHazards = [];
  let soundEnabled = false;
  let webAudioContext = null;
  let alarmMasterGain = null;
  let alarmLoopTimer = 0;
  let alarmLoopGeneration = 0;
  let alarmLoopSeverity = "";
  let alarmEventSignature = "";
  let silencedAlarmSignature = "";

  function meaningfulAudibleHazard(hazard) {
    return hazard.severity === "CRITICAL" || /FLAME|GAS|AIR QUALITY|CRITICAL ENVIRONMENT/.test(hazard.event);
  }

  function alarmSourceLabel(source) {
    if (source === "CPS_NODE_V1") return "CPS Node V1";
    if (source === "PIKU_2_0_1") return "PIKU 2.0.1";
    if (source === "PIKU_2_1_REV_A") return "PIKU 2.1 Rev A";
    return source.replaceAll("_", " ");
  }

  function alarmSignature(hazards) {
    return hazards.map((hazard) => [hazard.source, hazard.event, hazard.severity].join("|")).sort().join(";");
  }

  function stopAlarmAudio() {
    alarmLoopGeneration += 1;
    if (alarmLoopTimer) clearTimeout(alarmLoopTimer);
    alarmLoopTimer = 0;
    alarmLoopSeverity = "";
    if (alarmMasterGain) {
      try {
        const now = webAudioContext ? webAudioContext.currentTime : 0;
        alarmMasterGain.gain.cancelScheduledValues(now);
        alarmMasterGain.gain.setValueAtTime(0, now);
        alarmMasterGain.disconnect();
      } catch (_) {}
      alarmMasterGain = null;
    }
  }

  function scheduleAlarmTone(master, frequency, offset, duration, volume) {
    if (!webAudioContext) return;
    const oscillator = webAudioContext.createOscillator();
    const envelope = webAudioContext.createGain();
    const start = webAudioContext.currentTime + offset;
    oscillator.type = "sine";
    oscillator.frequency.setValueAtTime(frequency, start);
    envelope.gain.setValueAtTime(0.0001, start);
    envelope.gain.exponentialRampToValueAtTime(volume, start + .012);
    envelope.gain.exponentialRampToValueAtTime(0.0001, start + duration);
    oscillator.connect(envelope);
    envelope.connect(master);
    oscillator.start(start);
    oscillator.stop(start + duration + .02);
  }

  function startAlarmAudio(severity) {
    if (!soundEnabled || !webAudioContext) return;
    if (alarmLoopTimer && alarmLoopSeverity === severity) return;
    stopAlarmAudio();
    alarmLoopSeverity = severity;
    const generation = ++alarmLoopGeneration;
    alarmMasterGain = webAudioContext.createGain();
    alarmMasterGain.gain.value = 1;
    alarmMasterGain.connect(webAudioContext.destination);
    const master = alarmMasterGain;
    const repeatMs = severity === "CRITICAL" ? 480 : 800;
    const playPattern = () => {
      if (generation !== alarmLoopGeneration || !soundEnabled || !alarmEventSignature || silencedAlarmSignature === alarmEventSignature) return;
      if (severity === "CRITICAL") {
        scheduleAlarmTone(master, 880, 0, .095, .22);
        scheduleAlarmTone(master, 1040, .175, .095, .22);
        scheduleAlarmTone(master, 880, .35, .095, .22);
      } else {
        scheduleAlarmTone(master, 660, 0, .09, .14);
        scheduleAlarmTone(master, 660, .20, .09, .14);
      }
      alarmLoopTimer = window.setTimeout(playPattern, repeatMs);
    };
    playPattern();
  }

  function renderSoundState(activeAlarm) {
    const acknowledged = Boolean(activeAlarm && silencedAlarmSignature === alarmEventSignature);
    text("sound-status", soundEnabled ? (acknowledged ? "SOUND: ENABLED - CURRENT ALERT SILENCED" : "SOUND: ENABLED") : "SOUND: MUTED");
    text("sound-toggle", soundEnabled ? "MUTE" : "ENABLE SOUND");
    $("alarm-silence").hidden = !activeAlarm;
  }

  function updateWebAlarm(hazards) {
    latestHazards = hazards;
    const meaningful = hazards.filter(meaningfulAudibleHazard);
    if (!meaningful.length) {
      alarmEventSignature = "";
      silencedAlarmSignature = "";
      stopAlarmAudio();
      $("audio-alarm-panel").className = "audio-alarm-panel normal";
      text("audio-alarm-title", "WEB HAZARD ALARM READY");
      text("audio-alarm-source", "Source: --");
      text("audio-alarm-event", "Event: no active meaningful hazard");
      text("audio-alarm-severity", "Severity: --");
      renderSoundState(false);
      return;
    }

    const eventSignature = alarmSignature(meaningful);
    if (eventSignature !== alarmEventSignature) {
      alarmEventSignature = eventSignature;
      silencedAlarmSignature = "";
    }
    const active = meaningful.filter((hazard) => hazard.state === "ONLINE");
    if (!active.length) {
      stopAlarmAudio();
      const lastKnown = meaningful[0];
      $("audio-alarm-panel").className = "audio-alarm-panel warning";
      text("audio-alarm-title", "HAZARD LAST KNOWN - AUDIO SILENT");
      text("audio-alarm-source", "Source: " + alarmSourceLabel(lastKnown.source));
      text("audio-alarm-event", "Event: " + lastKnown.event);
      text("audio-alarm-severity", "Severity: " + lastKnown.severity + " / not currently live");
      renderSoundState(false);
      return;
    }

    active.sort((a, b) => (a.severity === b.severity ? 0 : a.severity === "CRITICAL" ? -1 : 1));
    const primary = active[0];
    $("audio-alarm-panel").className = "audio-alarm-panel " + primary.severity.toLowerCase();
    text("audio-alarm-title", "GLOBAL ALERT - ACTIVE");
    text("audio-alarm-source", "Source: " + alarmSourceLabel(primary.source));
    text("audio-alarm-event", "Event: " + primary.event);
    text("audio-alarm-severity", "Severity: " + primary.severity);
    renderSoundState(true);
    if (soundEnabled && silencedAlarmSignature !== alarmEventSignature) startAlarmAudio(primary.severity);
    else stopAlarmAudio();
  }

  async function toggleHazardSound() {
    if (soundEnabled) {
      soundEnabled = false;
      stopAlarmAudio();
      renderSoundState(latestHazards.some((hazard) => meaningfulAudibleHazard(hazard) && hazard.state === "ONLINE"));
      return;
    }
    try {
      const AudioContextClass = window.AudioContext || window.webkitAudioContext;
      if (!AudioContextClass) throw new Error("Web Audio unavailable");
      if (!webAudioContext) webAudioContext = new AudioContextClass();
      await webAudioContext.resume();
      soundEnabled = true;
      updateWebAlarm(latestHazards);
    } catch (_) {
      soundEnabled = false;
      stopAlarmAudio();
      text("sound-status", "SOUND: UNAVAILABLE");
      text("sound-toggle", "ENABLE SOUND");
    }
  }

  function silenceCurrentAlarm() {
    if (!alarmEventSignature) return;
    silencedAlarmSignature = alarmEventSignature;
    stopAlarmAudio();
    updateWebAlarm(latestHazards);
  }

  let lastHazardSignature = "";
  function renderHazards(hazards) {
    updateWebAlarm(hazards);
    const signature = JSON.stringify(hazards.map((hazard) => [hazard.source, hazard.event, hazard.severity, hazard.state, Math.floor((Date.now() - hazard.observed) / 1000)]));
    if (signature === lastHazardSignature) return;
    lastHazardSignature = signature;
    const list = $("hazard-list");
    list.replaceChildren();
    if (!hazards.length) {
      const clear = document.createElement("div");
      clear.className = "hazard normal";
      const strong = document.createElement("strong");
      strong.textContent = "NO ACTIVE HAZARD REPORTED";
      const state = document.createElement("span");
      state.className = "severity";
      state.textContent = "CLEAR";
      clear.append(strong, state);
      list.append(clear);
      return;
    }
    hazards.forEach((hazard) => {
      const row = document.createElement("div");
      row.className = "hazard " + hazard.severity.toLowerCase();
      const title = document.createElement("strong");
      title.textContent = hazard.source + ": " + hazard.event;
      const severity = document.createElement("span");
      severity.className = "severity";
      severity.textContent = hazard.severity;
      const detail = document.createElement("span");
      detail.textContent = "STATE: " + (hazard.state === "ONLINE" ? "ACTIVE" : "LAST KNOWN") + " | observed " + ageLabel(Date.now() - hazard.observed);
      row.append(title, severity, detail);
      list.append(row);
    });
  }

  function renderSystemState() {
    ["node", "p20", "p21"].forEach(renderFreshness);
    if (sources.node.lastGood) renderNode(sources.node.lastGood);
    const hazards = hazardsForNode().concat(hazardsForRobot("p20", "PIKU_2_0_1"), hazardsForRobot("p21", "PIKU_2_1_REV_A"));
    renderHazards(hazards);
    const statuses = Object.values(sources).map((source) => statusFor(source));
    let global = "NORMAL";
    if (hazards.some((hazard) => hazard.severity === "CRITICAL")) global = "CRITICAL";
    else if (hazards.length) global = "WARNING";
    else if (statuses.some((status) => status !== "ONLINE")) global = "DEGRADED";
    setBadge("global-status", global);
    text("global-summary", hazards.length ? hazards.length + " reported hazard" + (hazards.length === 1 ? "" : "s") : (global === "NORMAL" ? "All nodes reporting, no active hazard" : "No active hazard; node telemetry degraded"));
    renderPeerDiagnostics("p20");
    renderPeerDiagnostics("p21");
  }

  function controlError(error) {
    return error && error.name === "AbortError" ? "timed out" : (error && error.message ? "failed (" + error.message + ")" : "failed");
  }

  async function controlGet(base, path) {
    const controller = new AbortController();
    const timer = setTimeout(() => controller.abort(), CONTROL_TIMEOUT_MS);
    const started = performance.now();
    try {
      const response = await fetch(base + path, { method: "GET", signal: controller.signal, cache: "no-store" });
      if (!response.ok) throw new Error("HTTP " + response.status);
      return { rtt: performance.now() - started };
    } finally {
      clearTimeout(timer);
    }
  }

  async function controlPostJson(path, params, requestController) {
    const controller = requestController || new AbortController();
    const timer = setTimeout(() => controller.abort(), CONTROL_TIMEOUT_MS);
    const body = new URLSearchParams(params || {});
    try {
      const response = await fetch(path, {
        method: "POST",
        headers: { "Content-Type": "application/x-www-form-urlencoded;charset=UTF-8" },
        body,
        signal: controller.signal,
        cache: "no-store"
      });
      if (!response.ok) throw new Error("HTTP " + response.status);
      const data = await response.json();
      if (!data || typeof data !== "object") throw new Error("Malformed control response");
      return data;
    } finally {
      clearTimeout(timer);
    }
  }

  const directSessionTimers = { p20: 0, p21: 0 };

  function startDirectControlSession(key) {
    const renew = () => controlPostJson("/api/control/session", {
      node_id: peerEndpoints[key].nodeId, active: "1"
    }).catch(() => {});
    renew();
    if (directSessionTimers[key]) clearInterval(directSessionTimers[key]);
    directSessionTimers[key] = window.setInterval(renew, 1000);
  }

  function endDirectControlSession(key) {
    if (directSessionTimers[key]) clearInterval(directSessionTimers[key]);
    directSessionTimers[key] = 0;
    return controlPostJson("/api/control/session", {
      node_id: peerEndpoints[key].nodeId, active: "0"
    }).catch(() => null);
  }

  function reportPeerHealth(key, kind, ok, detail = {}) {
    const now = Date.now();
    if (now - healthReportAt[key][kind] < 3000) return;
    healthReportAt[key][kind] = now;
    const error = String(detail.error || "").slice(0, 39);
    controlPostJson("/api/peers/health", {
      node_id: peerEndpoints[key].nodeId,
      kind,
      ok: ok ? "true" : "false",
      rtt_ms: String(Math.max(0, Math.round(detail.rtt || 0))),
      error,
      command: String(detail.command || "").slice(0, 15),
      sequence: String(Math.max(0, Math.round(detail.sequence || 0))),
      transport: detail.transport === "nrf" ? "nrf" : "wifi"
    }).catch(() => {});
  }

  function renderPeerDiagnostics(key) {
    const endpoint = peerEndpoints[key];
    const peer = endpoint.registry;
    const telemetry = statusFor(sources[key]);
    const control = peer && peer.control ? peer.control : {};
    const transport = key === "p21" ? p21SelectedLink : "wifi";
    const ip = endpoint.base.replace(/^https?:\/\//, "");
    text(key + "-endpoint-ip", endpoint.available ? ip : "UNRESOLVED");
    text(key + "-endpoint-detail", endpoint.available ? "Wi-Fi " + ip + " | " + endpoint.source : "Wi-Fi endpoint unresolved | " + endpoint.source);
    text(key + "-health-detail", "Telemetry " + telemetry + " | Control " + (control.state || "UNKNOWN"));
    const nrf = key === "p21" ? " | nRF " + (p21RfReachable() ? "available" : "unavailable") : "";
    text(key + "-control-detail", "Transport " + transport.toUpperCase() + nrf + " | RTT " +
      (Number.isFinite(control.rtt_ms) ? control.rtt_ms + " ms" : "--") + " | Error " + (control.last_error || "--"));
    const open = $(key + "-open");
    if (open && open.href !== endpoint.base + "/") open.href = endpoint.base + "/";
  }

  function cancelHoldForEndpointChange(key, oldBase) {
    if (key === "p20" && p20HeldDirection) {
      const sequence = p20SequenceReady ? nextP20Sequence() : 1;
      p20Generation += 1;
      clearP20MotionState();
      endDirectControlSession("p20");
      try { fetch(oldBase + "/cmd?move=STOP&seq=" + sequence, { method: "GET", cache: "no-store", keepalive: true }); } catch (_) {}
      controlMessage("p20", "Endpoint changed: old path STOP sent; fresh press required", true);
    }
    if (key === "p21" && p21HeldDirection) {
      const oldLink = p21HeldLink || p21SelectedLink;
      const sequence = p21SequenceReady ? nextP21Sequence() : 1;
      p21Generation += 1;
      clearP21MotionState();
      if (oldLink === "wifi") {
        endDirectControlSession("p21");
        try { fetch(oldBase + "/cmd?move=STOP&seq=" + sequence, { method: "GET", cache: "no-store", keepalive: true }); } catch (_) {}
      } else {
        const body = new URLSearchParams();
        if (navigator.sendBeacon) navigator.sendBeacon("/api/piku21/stop", body);
        else { try { fetch("/api/piku21/stop", { method: "POST", body, keepalive: true }); } catch (_) {} }
      }
      controlMessage("p21", "Endpoint changed: old path STOP sent; fresh press required", true);
    }
  }

  function applyPeerEndpoint(key, peer) {
    if (!peer || peer.node_id !== peerEndpoints[key].nodeId) return;
    const endpoint = peerEndpoints[key];
    if (!peer.available) {
      if (endpoint.available) cancelHoldForEndpointChange(key, endpoint.base);
      endpoint.available = false;
      endpoint.source = peer.resolution_source || "NONE";
      endpoint.registry = peer;
      sources[key].lastSuccess = 0;
      sources[key].error = "endpoint unresolved";
      renderPeerDiagnostics(key);
      return;
    }
    if (typeof peer.base_url !== "string" || !/^http:\/\/\d{1,3}(?:\.\d{1,3}){3}$/.test(peer.base_url)) return;
    const changed = endpoint.base !== peer.base_url;
    if (changed) cancelHoldForEndpointChange(key, endpoint.base);
    endpoint.base = peer.base_url;
    endpoint.source = peer.resolution_source || "NONE";
    endpoint.available = true;
    endpoint.registry = peer;
    sources[key].url = endpoint.base + "/data";
    renderPeerDiagnostics(key);
  }

  async function pollPeers() {
    if (peerPollInFlight) return;
    peerPollInFlight = true;
    const controller = new AbortController();
    const timer = setTimeout(() => controller.abort(), PEER_TIMEOUT_MS);
    try {
      const response = await fetch("/api/peers", { signal: controller.signal, cache: "no-store" });
      if (!response.ok) throw new Error("HTTP " + response.status);
      const body = await response.json();
      if (!body || !Array.isArray(body.peers)) throw new Error("Malformed peer registry");
      for (const peer of body.peers) {
        if (peer.node_id === peerEndpoints.p20.nodeId) applyPeerEndpoint("p20", peer);
        if (peer.node_id === peerEndpoints.p21.nodeId) applyPeerEndpoint("p21", peer);
      }
    } catch (_) {
      renderPeerDiagnostics("p20");
      renderPeerDiagnostics("p21");
    } finally {
      clearTimeout(timer);
      peerPollInFlight = false;
    }
  }

  function validPrivateIpv4(textValue) {
    const parts = String(textValue).trim().split(".");
    if (parts.length !== 4 || parts.some((part) => !/^\d{1,3}$/.test(part) || Number(part) > 255)) return false;
    const octets = parts.map(Number);
    return octets[0] === 10 || (octets[0] === 172 && octets[1] >= 16 && octets[1] <= 31) ||
      (octets[0] === 192 && octets[1] === 168);
  }

  async function changeManualEndpoint(key, clear) {
    const input = $(key + "-manual-ip");
    const ip = input ? input.value.trim() : "";
    if (!clear && !validPrivateIpv4(ip)) {
      controlMessage(key, "Manual endpoint rejected: enter a private IPv4 address", true);
      return;
    }
    if (key === "p20" && p20HeldDirection) await stopP20("STOP before endpoint change");
    if (key === "p21" && p21HeldDirection) await stopP21("STOP before endpoint change");
    await endDirectControlSession(key);
    try {
      await controlPostJson(clear ? "/api/peers/override/clear" : "/api/peers/override", {
        node_id: peerEndpoints[key].nodeId, ip
      });
      controlMessage(key, clear ? "Manual endpoint cleared" : "Manual endpoint accepted", false);
      await pollPeers();
    } catch (error) {
      controlMessage(key, "Endpoint change " + controlError(error), true);
    }
  }

  let p20Sequence = 0;
  let p20SequenceReady = false;
  let p20HeldDirection = "";
  let p20HeldBase = "";
  let p20ActivePointer = null;
  let p20HoldTimer = 0;
  let p20Generation = 0;
  let p20MoveRequestToken = 0;
  let p20RequestSerial = 0;
  let p20PendingMove = null;
  let p20Transitioning = false;
  let safetyStopSent = false;

  function syncP20Sequence(value) {
    if (Number.isSafeInteger(value) && value >= 0) {
      p20Sequence = Math.max(p20Sequence, value);
      p20SequenceReady = true;
      if (!p20HeldDirection) controlMessage("p20", "Wi-Fi direct control ready", false);
    }
  }

  function nextP20Sequence() { p20Sequence += 1; return p20Sequence; }
  async function p20Request(path, base = p20HeldBase || peerEndpoints.p20.base) {
    const command = path.includes("move=") ? new URLSearchParams(path.split("?")[1] || "").get("move") || "" : path.includes("mode") ? "MODE" : "";
    const sequence = Number(new URLSearchParams(path.split("?")[1] || "").get("seq") || 0);
    try {
      const result = await controlGet(base, path);
      reportPeerHealth("p20", "control", true, { rtt: result.rtt, command, sequence, transport: "wifi" });
      return result;
    } catch (error) {
      reportPeerHealth("p20", "control", false, { error: controlError(error), command, sequence, transport: "wifi" });
      throw error;
    }
  }

  function updateP20ControlAvailability() {
    const telemetryStatus = statusFor(sources.p20);
    const liveManual = telemetryStatus === "ONLINE" && sources.p20.lastGood && sources.p20.lastGood.mode === "MANUAL";
    document.querySelectorAll("[data-p20-move]").forEach((button) => { button.disabled = !peerEndpoints.p20.available || !p20SequenceReady || !liveManual || p20Transitioning; });
    $("p20-manual").disabled = p20Transitioning;
    $("p20-auto").disabled = p20Transitioning;
    if (telemetryStatus !== "ONLINE" && p20HeldDirection && !p20Transitioning) stopP20("Safety STOP: telemetry is no longer live");
  }

  async function issueP20Move(direction, generation) {
    if (!p20SequenceReady || generation !== p20Generation || p20HeldDirection !== direction) return;
    if (p20MoveRequestToken) {
      p20PendingMove = { direction, generation };
      return;
    }
    const token = ++p20RequestSerial;
    p20MoveRequestToken = token;
    const sequence = nextP20Sequence();
    try {
      await p20Request("/cmd?move=" + encodeURIComponent(direction) + "&seq=" + sequence);
      if (generation === p20Generation) controlMessage("p20", direction + " sent directly to .21", false);
    } catch (error) {
      if (generation === p20Generation) controlMessage("p20", direction + " failed: " + controlError(error), true);
    } finally {
      if (p20MoveRequestToken !== token) return;
      p20MoveRequestToken = 0;
      const pending = p20PendingMove;
      p20PendingMove = null;
      if (pending && pending.generation === p20Generation && p20HeldDirection === pending.direction) {
        issueP20Move(pending.direction, pending.generation);
      }
    }
  }

  function beginP20(direction, button, event) {
    if (button.disabled || p20ActivePointer !== null) return;
    event.preventDefault();
    safetyStopSent = false;
    p20Generation += 1;
    p20ActivePointer = event.pointerId === undefined ? "keyboard" : event.pointerId;
    p20HeldDirection = direction;
    p20HeldBase = peerEndpoints.p20.base;
    startDirectControlSession("p20");
    button.classList.add("held");
    if (event.pointerId !== undefined) { try { button.setPointerCapture(event.pointerId); } catch (_) {} }
    issueP20Move(direction, p20Generation);
    p20HoldTimer = window.setInterval(() => issueP20Move(direction, p20Generation), P20_HOLD_MS);
  }

  function clearP20MotionState() {
    if (p20HoldTimer) clearInterval(p20HoldTimer);
    p20HoldTimer = 0;
    p20HeldDirection = "";
    p20HeldBase = "";
    p20ActivePointer = null;
    p20PendingMove = null;
    p20MoveRequestToken = 0;
    document.querySelectorAll("[data-p20-move].held").forEach((button) => button.classList.remove("held"));
  }

  function stopP20(reason = "STOP sent directly to .21") {
    const stopBase = p20HeldBase || peerEndpoints.p20.base;
    p20Generation += 1;
    clearP20MotionState();
    flashStop("p20-stop");
    controlMessage("p20", "STOP requested immediately", false);
    const stopGeneration = p20Generation;
    const sequence = p20SequenceReady ? nextP20Sequence() : 1;
    return p20Request("/cmd?move=STOP&seq=" + sequence, stopBase)
      .then(() => { if (stopGeneration === p20Generation) controlMessage("p20", reason, false); return true; })
      .catch((error) => { if (stopGeneration === p20Generation) controlMessage("p20", "STOP failed: " + controlError(error), true); return false; })
      .finally(() => endDirectControlSession("p20"));
  }

  async function setP20Mode(mode) {
    if (p20Transitioning) return;
    p20Transitioning = true;
    updateP20ControlAvailability();
    controlMessage("p20", "Stopping before " + mode + "...", false);
    await stopP20("STOP confirmed before " + mode);
    try {
      await p20Request("/mode?set=" + mode);
      controlMessage("p20", mode + " requested; awaiting telemetry", false);
    } catch (error) {
      controlMessage("p20", mode + " failed: " + controlError(error), true);
    } finally {
      p20Transitioning = false;
      updateP20ControlAvailability();
    }
  }

  let p21SelectedLink = "wifi";
  let p21Sequence = 0;
  let p21SequenceReady = false;
  let p21HeldDirection = "";
  let p21HeldBase = "";
  let p21HeldLink = "";
  let p21ActivePointer = null;
  let p21HoldTimer = 0;
  let p21Generation = 0;
  let p21MoveRequestToken = 0;
  let p21RequestSerial = 0;
  let p21PendingMove = null;
  let p21NrfMoveController = null;
  let p21Transitioning = false;
  let p21SpeedTimer = 0;
  let p21PendingSpeed = 70;
  let p21SpeedEditing = false;
  let p21SpeedInFlight = false;
  let p21SpeedQueued = false;
  let lastConfirmedPiku21Mode = "";
  let lastConfirmedPiku21ModeTime = 0;
  let p21WifiControlLastSuccess = 0;
  let p21NrfControlLastSuccess = 0;

  function confirmP21Mode(mode, observedAt) {
    if (mode !== "MANUAL" && mode !== "AUTO") return;
    lastConfirmedPiku21Mode = mode;
    lastConfirmedPiku21ModeTime = observedAt;
  }

  function p21ControlSuccessRecent(timestamp) {
    return Boolean(timestamp && Date.now() - timestamp <= OFFLINE_MS);
  }

  function noteP21ControlSuccess(link) {
    if (link === "wifi") p21WifiControlLastSuccess = Date.now();
    else {
      p21NrfControlLastSuccess = Date.now();
      reportPeerHealth("p21", "control", true, { transport: "nrf" });
    }
    renderP21ControlState();
  }

  function syncP21Sequence(value) {
    if (Number.isSafeInteger(value) && value >= 0) {
      p21Sequence = Math.max(p21Sequence, value);
      p21SequenceReady = true;
      if (!p21HeldDirection && !p21Transitioning) controlMessage("p21", "Selected control link ready", false);
    }
  }

  function nextP21Sequence() { p21Sequence += 1; return p21Sequence; }
  async function p21Request(path, base = p21HeldBase || peerEndpoints.p21.base) {
    const query = new URLSearchParams(path.split("?")[1] || "");
    const command = query.get("move") || (path.includes("speed") ? "SPEED" : path.includes("mode") ? "MODE" : "");
    const sequence = Number(query.get("seq") || 0);
    try {
      const result = await controlGet(base, path);
      reportPeerHealth("p21", "control", true, { rtt: result.rtt, command, sequence, transport: "wifi" });
      return result;
    } catch (error) {
      reportPeerHealth("p21", "control", false, { error: controlError(error), command, sequence, transport: "wifi" });
      throw error;
    }
  }

  function clearP21MotionState() {
    if (p21HoldTimer) clearInterval(p21HoldTimer);
    if (p21SpeedTimer) clearTimeout(p21SpeedTimer);
    p21HoldTimer = 0;
    p21SpeedTimer = 0;
    p21SpeedQueued = false;
    p21HeldDirection = "";
    p21HeldBase = "";
    p21HeldLink = "";
    p21ActivePointer = null;
    p21PendingMove = null;
    p21MoveRequestToken = 0;
    if (p21NrfMoveController) p21NrfMoveController.abort();
    p21NrfMoveController = null;
    document.querySelectorAll("[data-p21-move].held").forEach((button) => button.classList.remove("held"));
  }

  function p21RfReachable() {
    const node = sources.node.lastGood;
    if (p21ControlSuccessRecent(p21NrfControlLastSuccess)) return true;
    if (statusFor(sources.node) === "OFFLINE" || !node || !node.nrf24) return false;
    return Boolean(node.nrf24.hardware === "READY" && (node.nrf24.peer_reachable === true || node.nrf24.successful_ack_fresh === true));
  }

  function p21DirectionsEnabled(confirmedMode, sequenceReady, selectedControlAvailable, transitioning) {
    return confirmedMode === "MANUAL" && sequenceReady && selectedControlAvailable && !transitioning;
  }

  function renderP21ControlState() {
    const wifiStatus = statusFor(sources.p21);
    const wifiControlRecent = p21ControlSuccessRecent(p21WifiControlLastSuccess);
    const wifiControlAvailable = peerEndpoints.p21.available && (wifiStatus !== "OFFLINE" || wifiControlRecent);
    const nrfControlAvailable = p21RfReachable();
    const confirmedManual = lastConfirmedPiku21Mode === "MANUAL";
    const sequenceReady = p21SelectedLink === "nrf" || p21SequenceReady;
    const selectedControlAvailable = p21SelectedLink === "wifi" ? wifiControlAvailable : nrfControlAvailable;
    const enabled = p21DirectionsEnabled(lastConfirmedPiku21Mode, sequenceReady, selectedControlAvailable, p21Transitioning);
    text("p21-mode", wifiStatus === "ONLINE" ? (lastConfirmedPiku21Mode || "--") : (lastConfirmedPiku21Mode ? lastConfirmedPiku21Mode + " - last confirmed (" + ageLabel(Date.now() - lastConfirmedPiku21ModeTime) + ")" : "--"));
    $("p21-manual").classList.toggle("active", lastConfirmedPiku21Mode === "MANUAL");
    $("p21-auto").classList.toggle("active", lastConfirmedPiku21Mode === "AUTO");
    document.querySelectorAll("[data-p21-move]").forEach((button) => { button.disabled = !enabled; });
    $("p21-speed").disabled = !enabled;
    $("p21-link-wifi").classList.toggle("active", p21SelectedLink === "wifi");
    $("p21-link-nrf").classList.toggle("active", p21SelectedLink === "nrf");
    $("p21-link-wifi").disabled = p21Transitioning;
    $("p21-link-nrf").disabled = p21Transitioning;
    $("p21-manual").disabled = p21Transitioning;
    $("p21-auto").disabled = p21Transitioning;
    const wifiSelected = p21SelectedLink === "wifi";
    text("p21-control-path", wifiSelected ? "SELECTED: Wi-Fi DIRECT" : "SELECTED: nRF24 VIA CPS NODE V1");
    text("comm-p21-link", wifiSelected ? "PIKU 2.1 SELECTED CONTROL LINK: Wi-Fi DIRECT" : "PIKU 2.1 SELECTED CONTROL LINK: nRF24 M2M");
    text("p21-control-label", wifiSelected ? "Wi-Fi direct movement" : "nRF24 movement via CPS Node V1");
    text("p21-speed-label", wifiSelected ? "Wi-Fi speed" : "nRF24 speed");
    text("p21-wifi-health", "TELEMETRY " + wifiStatus + " / " + (wifiControlRecent ? "CONTROL RECENT SUCCESS" : wifiControlAvailable ? "CONTROL AVAILABLE" : "CONTROL UNAVAILABLE"));
    let advisory = "Manual fallback selection; no automatic failover";
    let advisoryWarning = false;
    if (wifiSelected && !wifiControlAvailable && nrfControlAvailable) {
      advisory = "Wi-Fi degraded - nRF available";
      advisoryWarning = true;
    } else if (!wifiSelected && !nrfControlAvailable && wifiControlAvailable) {
      advisory = "nRF degraded - Wi-Fi available";
      advisoryWarning = true;
    } else if (wifiStatus === "STALE" && confirmedManual) {
      advisory = "Telemetry stale - control remains available using last confirmed MANUAL mode";
      advisoryWarning = true;
    } else if (wifiStatus === "OFFLINE" && selectedControlAvailable && confirmedManual) {
      advisory = "Telemetry offline - selected control path recently succeeded using last confirmed MANUAL mode";
      advisoryWarning = true;
    }
    if (p21Transitioning) advisory += " | directions disabled during safe link/mode transition";
    else if (!lastConfirmedPiku21Mode) advisory += " | directions disabled: no mode has been confirmed";
    else if (!confirmedManual) advisory += " | directions disabled: confirmed AUTO";
    else if (!sequenceReady) advisory += " | directions disabled: command sequence unavailable";
    else if (!selectedControlAvailable) advisory += " | directions disabled: selected control path unavailable";
    text("p21-link-advisory", advisory);
    $("p21-link-advisory").className = advisoryWarning || !enabled ? "inline-status warning" : "inline-status";
    if (!enabled && p21HeldDirection && !p21Transitioning) stopP21("Safety STOP: selected control state is unavailable");
  }

  async function issueP21WifiMove(direction, generation) {
    if (!p21SequenceReady || generation !== p21Generation || p21HeldDirection !== direction) return;
    if (p21MoveRequestToken) { p21PendingMove = { direction, generation, link: "wifi" }; return; }
    const token = ++p21RequestSerial;
    p21MoveRequestToken = token;
    const sequence = nextP21Sequence();
    try {
      await p21Request("/cmd?move=" + encodeURIComponent(direction) + "&seq=" + sequence);
      noteP21ControlSuccess("wifi");
      if (generation === p21Generation) controlMessage("p21", direction + " sent directly to .22", false);
    } catch (error) {
      if (generation === p21Generation) controlMessage("p21", "Wi-Fi command " + controlError(error) + " - retry available", true);
    } finally {
      finishP21MoveRequest(token);
    }
  }

  async function issueP21NrfMove(direction, generation) {
    if (generation !== p21Generation || p21HeldDirection !== direction) return;
    if (p21MoveRequestToken) { p21PendingMove = { direction, generation, link: "nrf" }; return; }
    const token = ++p21RequestSerial;
    p21MoveRequestToken = token;
    const moveController = new AbortController();
    p21NrfMoveController = moveController;
    try {
      const reply = await controlPostJson("/api/piku21/drive", { command: direction }, moveController);
      if (generation === p21Generation) {
        const renewed = reply.rf_transmitted === false;
        if (reply.rf_ack === true) noteP21ControlSuccess("nrf");
        controlMessage("p21", !renewed && reply.rf_ack === false ? "nRF ACK failed - Wi-Fi available; retry available" : renewed ? direction + " nRF lease renewed" : direction + " sent by nRF (ACK OK)", !renewed && reply.rf_ack === false);
      }
    } catch (error) {
      if (generation === p21Generation) controlMessage("p21", "nRF command " + controlError(error) + " - retry available", true);
    } finally {
      if (p21NrfMoveController === moveController) p21NrfMoveController = null;
      finishP21MoveRequest(token);
    }
  }

  function finishP21MoveRequest(token) {
    if (p21MoveRequestToken !== token) return;
    p21MoveRequestToken = 0;
    const pending = p21PendingMove;
    p21PendingMove = null;
    if (!pending || pending.generation !== p21Generation || p21HeldDirection !== pending.direction) return;
    const heldLink = p21HeldLink || p21SelectedLink;
    if (pending.link === "wifi" && heldLink === "wifi") issueP21WifiMove(pending.direction, pending.generation);
    if (pending.link === "nrf" && heldLink === "nrf") issueP21NrfMove(pending.direction, pending.generation);
  }

  function sendP21Move(direction, generation) {
    if ((p21HeldLink || p21SelectedLink) === "wifi") issueP21WifiMove(direction, generation);
    else issueP21NrfMove(direction, generation);
  }

  function beginP21(direction, button, event) {
    if (button.disabled || p21ActivePointer !== null) return;
    event.preventDefault();
    safetyStopSent = false;
    p21Generation += 1;
    p21ActivePointer = event.pointerId === undefined ? "keyboard" : event.pointerId;
    p21HeldDirection = direction;
    p21HeldBase = peerEndpoints.p21.base;
    p21HeldLink = p21SelectedLink;
    if (p21HeldLink === "wifi") startDirectControlSession("p21");
    button.classList.add("held");
    if (event.pointerId !== undefined) { try { button.setPointerCapture(event.pointerId); } catch (_) {} }
    const generation = p21Generation;
    sendP21Move(direction, generation);
    const interval = p21HeldLink === "wifi" ? P20_HOLD_MS : P21_HOLD_MS;
    p21HoldTimer = window.setInterval(() => sendP21Move(direction, generation), interval);
  }

  async function sendP21StopTransport(link, generation, description, base = peerEndpoints.p21.base) {
    try {
      if (link === "wifi") {
        const sequence = p21SequenceReady ? nextP21Sequence() : 1;
        await p21Request("/cmd?move=STOP&seq=" + sequence, base);
        noteP21ControlSuccess("wifi");
        if (generation === p21Generation) controlMessage("p21", description + " via Wi-Fi", false);
        return true;
      }
      const reply = await controlPostJson("/api/piku21/stop");
      if (reply.rf_ack === true) noteP21ControlSuccess("nrf");
      if (generation === p21Generation) controlMessage("p21", reply.rf_ack === false ? "nRF ACK failed - Wi-Fi available; retry available" : description + " via nRF (ACK OK)", reply.rf_ack === false);
      return reply.rf_ack !== false;
    } catch (error) {
      if (generation === p21Generation) controlMessage("p21", (link === "wifi" ? "Wi-Fi" : "nRF") + " STOP " + controlError(error) + " - retry available", true);
      return false;
    }
  }

  function stopP21(reason = "STOP confirmed") {
    const link = p21HeldLink || p21SelectedLink;
    const stopBase = p21HeldBase || peerEndpoints.p21.base;
    p21Generation += 1;
    clearP21MotionState();
    flashStop("p21-stop");
    controlMessage("p21", "STOP requested immediately via " + (link === "wifi" ? "Wi-Fi" : "nRF"), false);
    return sendP21StopTransport(link, p21Generation, reason, stopBase)
      .finally(() => { if (link === "wifi") endDirectControlSession("p21"); });
  }

  async function switchP21Link(nextLink) {
    if (nextLink === p21SelectedLink || p21Transitioning) return;
    const oldLink = p21SelectedLink;
    p21Generation += 1;
    clearP21MotionState();
    flashStop("p21-stop");
    p21Transitioning = true;
    controlMessage("p21", "Stopping old " + (oldLink === "wifi" ? "Wi-Fi" : "nRF") + " path...", false);
    const stopPromise = sendP21StopTransport(oldLink, p21Generation, "Old path STOP confirmed");
    p21SelectedLink = nextLink;
    renderP21ControlState();
    await stopPromise;
    p21Transitioning = false;
    renderP21ControlState();
  }

  async function setP21Mode(mode) {
    if (p21Transitioning) return;
    const currentLink = p21SelectedLink;
    p21Generation += 1;
    clearP21MotionState();
    flashStop("p21-stop");
    p21Transitioning = true;
    renderP21ControlState();
    controlMessage("p21", "Stopping before " + mode + "...", false);
    await sendP21StopTransport(currentLink, p21Generation, "STOP confirmed before " + mode);
    try {
      await p21Request("/mode?set=" + mode);
      noteP21ControlSuccess("wifi");
      controlMessage("p21", mode + " requested; awaiting telemetry confirmation", false);
    } catch (error) {
      controlMessage("p21", mode + " request " + controlError(error) + " - retry available", true);
    } finally {
      p21Transitioning = false;
      renderP21ControlState();
    }
  }

  function queueP21Speed(percent) {
    if ($("p21-speed").disabled) return;
    p21PendingSpeed = Math.max(0, Math.min(100, Math.round(percent)));
    text("p21-speed-value", p21PendingSpeed + "%");
    if (p21SpeedInFlight) { p21SpeedQueued = true; return; }
    if (p21SpeedTimer) return;
    p21SpeedTimer = window.setTimeout(flushP21Speed, SPEED_THROTTLE_MS);
  }

  async function flushP21Speed() {
    p21SpeedTimer = 0;
    if (p21SpeedInFlight || $("p21-speed").disabled) return;
    const generation = p21Generation;
    const link = p21SelectedLink;
    const percent = p21PendingSpeed;
    p21SpeedInFlight = true;
    p21SpeedQueued = false;
    try {
      if (link === "wifi") {
        await p21Request("/speed?set=" + percent);
        noteP21ControlSuccess("wifi");
        if (generation === p21Generation) controlMessage("p21", "Wi-Fi speed set to " + percent + "%", false);
      } else {
        const reply = await controlPostJson("/api/piku21/speed", { percent });
        if (reply.rf_ack === true) noteP21ControlSuccess("nrf");
        if (generation === p21Generation) controlMessage("p21", reply.rf_ack === false ? "nRF ACK failed - Wi-Fi available; retry available" : "nRF speed set to " + percent + "%", reply.rf_ack === false);
      }
    } catch (error) {
      if (generation === p21Generation) controlMessage("p21", (link === "wifi" ? "Wi-Fi" : "nRF") + " speed " + controlError(error) + " - retry available", true);
    } finally {
      p21SpeedInFlight = false;
      if (p21SpeedQueued && !$("p21-speed").disabled) {
        p21SpeedTimer = window.setTimeout(flushP21Speed, SPEED_THROTTLE_MS);
      }
    }
  }

  function flashStop(id) {
    const button = $(id);
    if (!button) return;
    button.classList.add("held");
    window.setTimeout(() => button.classList.remove("held"), 120);
  }

  function controlMessage(key, message, isError) {
    const target = $(key + "-control-status");
    if (!target) return;
    target.textContent = message;
    target.className = isError ? "inline-status error" : "inline-status ok";
  }

  function bindHold(selector, begin, stop) {
    document.querySelectorAll(selector).forEach((button) => {
      button.addEventListener("pointerdown", (event) => begin(button.dataset.p20Move || button.dataset.p21Move, button, event));
      button.addEventListener("pointerup", (event) => stop(event));
      button.addEventListener("pointercancel", (event) => stop(event));
      button.addEventListener("lostpointercapture", (event) => stop(event));
      button.addEventListener("pointerleave", (event) => {
        if (button.hasPointerCapture && button.hasPointerCapture(event.pointerId)) return;
        stop(event);
      });
      button.addEventListener("contextmenu", (event) => event.preventDefault());
      button.addEventListener("keydown", (event) => {
        if ((event.key === " " || event.key === "Enter") && !event.repeat) begin(button.dataset.p20Move || button.dataset.p21Move, button, event);
      });
      button.addEventListener("keyup", (event) => { if (event.key === " " || event.key === "Enter") stop(); });
    });
  }

  function safetyStop() {
    if (safetyStopSent) return;
    safetyStopSent = true;
    const stopP20Needed = Boolean(p20HeldDirection) || Boolean(sources.p20.lastGood && sources.p20.lastGood.mode === "MANUAL");
    const stopP21Needed = Boolean(p21HeldDirection) || Boolean(sources.p21.lastGood && sources.p21.lastGood.mode === "MANUAL");
    const p20StopBase = p20HeldBase || peerEndpoints.p20.base;
    const p21StopBase = p21HeldBase || peerEndpoints.p21.base;
    const p21Link = p21HeldLink || p21SelectedLink;
    p20Generation += 1;
    p21Generation += 1;
    clearP20MotionState();
    clearP21MotionState();
    endDirectControlSession("p20");
    endDirectControlSession("p21");
    if (stopP20Needed) {
      const sequence = p20SequenceReady ? nextP20Sequence() : 1;
      try { fetch(p20StopBase + "/cmd?move=STOP&seq=" + sequence, { method: "GET", cache: "no-store", keepalive: true }); } catch (_) {}
    }
    if (stopP21Needed && p21Link === "wifi") {
      const sequence = p21SequenceReady ? nextP21Sequence() : 1;
      try { fetch(p21StopBase + "/cmd?move=STOP&seq=" + sequence, { method: "GET", cache: "no-store", keepalive: true }); } catch (_) {}
    }
    if (stopP21Needed && p21Link === "nrf") {
      const body = new URLSearchParams();
      if (navigator.sendBeacon) navigator.sendBeacon("/api/piku21/stop", body);
      else { try { fetch("/api/piku21/stop", { method: "POST", body, keepalive: true }); } catch (_) {} }
    }
  }

  function releaseP20(event) {
    if (p20ActivePointer === null) return;
    if (event && event.pointerId !== undefined && p20ActivePointer !== event.pointerId) return;
    stopP20();
  }

  function releaseP21(event) {
    if (p21ActivePointer === null) return;
    if (event && event.pointerId !== undefined && p21ActivePointer !== event.pointerId) return;
    stopP21();
  }

  bindHold("[data-p20-move]", beginP20, releaseP20);
  bindHold("[data-p21-move]", beginP21, releaseP21);
  $("p20-stop").addEventListener("pointerdown", (event) => { event.preventDefault(); stopP20(); });
  $("p21-stop").addEventListener("pointerdown", (event) => { event.preventDefault(); stopP21(); });
  $("p20-manual").addEventListener("click", () => setP20Mode("MANUAL"));
  $("p20-auto").addEventListener("click", () => setP20Mode("AUTO"));
  $("p21-manual").addEventListener("click", () => setP21Mode("MANUAL"));
  $("p21-auto").addEventListener("click", () => setP21Mode("AUTO"));
  $("p21-link-wifi").addEventListener("click", () => switchP21Link("wifi"));
  $("p21-link-nrf").addEventListener("click", () => switchP21Link("nrf"));
  $("p20-override-set").addEventListener("click", () => changeManualEndpoint("p20", false));
  $("p20-override-clear").addEventListener("click", () => changeManualEndpoint("p20", true));
  $("p21-override-set").addEventListener("click", () => changeManualEndpoint("p21", false));
  $("p21-override-clear").addEventListener("click", () => changeManualEndpoint("p21", true));
  $("sound-toggle").addEventListener("click", toggleHazardSound);
  $("alarm-silence").addEventListener("click", silenceCurrentAlarm);
  $("p21-speed").addEventListener("pointerdown", () => { p21SpeedEditing = true; });
  $("p21-speed").addEventListener("input", (event) => { p21SpeedEditing = true; queueP21Speed(Number(event.target.value)); });
  $("p21-speed").addEventListener("change", (event) => { queueP21Speed(Number(event.target.value)); p21SpeedEditing = false; });
  document.addEventListener("visibilitychange", () => { if (document.hidden) safetyStop(); else safetyStopSent = false; });
  window.addEventListener("pagehide", safetyStop);
  window.addEventListener("pagehide", stopAlarmAudio);
  window.addEventListener("blur", () => { if (p20HeldDirection || p21HeldDirection) safetyStop(); });
  document.addEventListener("contextmenu", (event) => { if (event.target.closest(".dpad")) event.preventDefault(); });

  renderSystemState();
  renderP21ControlState();
  pollPeers();
  window.setInterval(pollPeers, PEER_POLL_MS);
  startTelemetryPolling();
  window.setInterval(renderSystemState, 250);
})();)CPSJS";
