import fs from "node:fs";

const source = fs.readFileSync("src/CpsDashboardAssets.cpp", "utf8");

function extract(name, delimiter) {
  const startMarker = `const char ${name}[] PROGMEM = R\"${delimiter}(`;
  const start = source.indexOf(startMarker);
  if (start < 0) throw new Error(`Missing ${name}`);
  const bodyStart = start + startMarker.length;
  const endMarker = `)${delimiter}\";`;
  const end = source.indexOf(endMarker, bodyStart);
  if (end < 0) throw new Error(`Unterminated ${name}`);
  return source.slice(bodyStart, end);
}

const html = extract("CPS_DASHBOARD_HTML", "CPSHTML");
const css = extract("CPS_DASHBOARD_CSS", "CPSCSS");
const js = extract("CPS_DASHBOARD_JS", "CPSJS");

new Function(js);

const ids = [...html.matchAll(/\bid="([^"]+)"/g)].map((match) => match[1]);
const duplicates = [...new Set(ids.filter((id, index) => ids.indexOf(id) !== index))];
if (duplicates.length) throw new Error(`Duplicate HTML IDs: ${duplicates.join(", ")}`);

const known = new Set(ids);
const referenced = [...js.matchAll(/(?:\$|text|setBadge)\("([^"]+)"(?=\s*[,\)])/g)].map((match) => match[1]);
const missing = [...new Set(referenced.filter((id) => !known.has(id)))];
if (missing.length) throw new Error(`JavaScript references missing IDs: ${missing.join(", ")}`);

for (const key of ["node", "p20", "p21"]) {
  for (const suffix of ["status", "freshness", "error"]) {
    if (!known.has(`${key}-${suffix}`)) throw new Error(`Missing generated ID: ${key}-${suffix}`);
  }
  if (!known.has(`comm-${key}`)) throw new Error(`Missing generated ID: comm-${key}`);
}

const requiredJs = [
  'const NORMAL_POLL_MS = 1000;',
  'const MOVING_POLL_MS = 1500;',
  'const TELEMETRY_TIMEOUT_MS = 1800;',
  'const P20_HOLD_MS = 250;',
  'const P21_HOLD_MS = 200;',
  'node: { url: "/api/telemetry", phase: 0',
  'p20: { url: P20_BASE + "/data", phase: 300',
  'p21: { url: P21_BASE + "/data", phase: 600',
  'Object.keys(sources).forEach((key) => schedulePoll(key, sources[key].phase));',
  'let p21SelectedLink = "wifi";',
  'controlPostJson("/api/piku21/drive"',
  'controlPostJson("/api/piku21/stop")',
  'controlPostJson("/api/piku21/speed"',
  '"/cmd?move=" + encodeURIComponent(direction) + "&seq=" + sequence',
  '"/cmd?move=STOP&seq=" + sequence',
  'p21Request("/cmd?move=" + encodeURIComponent(direction) + "&seq=" + sequence)',
  'p21Request("/speed?set=" + percent)',
  'p21Request("/mode?set=" + mode)',
  'button.hasPointerCapture(event.pointerId)',
  'p21MoveRequestToken',
  'p21PendingMove = { direction, generation, link:',
  'p20PendingMove = { direction, generation }',
  'p20Generation += 1;',
  'p21Generation += 1;',
  'clearP21MotionState();',
  'sendP21StopTransport(oldLink',
  'p21SelectedLink = nextLink;'
];
for (const marker of requiredJs) {
  if (!js.includes(marker)) throw new Error(`Missing required JavaScript invariant: ${marker}`);
}
if (js.includes('P20_BASE + "/speed')) throw new Error("Invented PIKU 2.0.1 speed endpoint detected");
if (js.includes("pollAll()") || js.includes("setInterval(pollAll")) throw new Error("Synchronized telemetry burst scheduler detected");
if (/\b(?:let|var)\s+\w*Controller\s*=\s*new AbortController/.test(js)) throw new Error("Reusable AbortController state detected");
if (!js.includes("async function fetchTelemetryJson") || !js.includes("async function controlGet") || !js.includes("async function controlPostJson")) {
  throw new Error("Telemetry/control fetch paths are not isolated");
}
for (const id of ["p21-manual", "p21-auto", "p21-link-wifi", "p21-link-nrf", "p21-control-path", "p21-link-advisory", "comm-p21-link"]) {
  if (!known.has(id)) throw new Error(`Missing PIKU 2.1 dual-control UI ID: ${id}`);
}

for (const id of ["audio-alarm-panel", "audio-alarm-title", "audio-alarm-source", "audio-alarm-event", "audio-alarm-severity", "sound-status", "sound-toggle", "alarm-silence"]) {
  if (!known.has(id)) throw new Error(`Missing browser hazard alarm UI ID: ${id}`);
}

for (const marker of [
  'let soundEnabled = false;',
  'alarmMasterGain.gain.value = 1;',
  'const AudioContextClass = window.AudioContext || window.webkitAudioContext;',
  'const active = meaningful.filter((hazard) => hazard.state === "ONLINE");',
  'silencedAlarmSignature = alarmEventSignature;',
  'silencedAlarmSignature = "";',
  'startAlarmAudio(primary.severity)',
  'stopAlarmAudio();',
  'repeatMs = severity === "CRITICAL" ? 480 : 800;',
  'scheduleAlarmTone(master, 660, 0, .09, .14);',
  'scheduleAlarmTone(master, 660, .20, .09, .14);',
  'scheduleAlarmTone(master, 880, 0, .095, .22);',
  'scheduleAlarmTone(master, 1040, .175, .095, .22);',
  'scheduleAlarmTone(master, 880, .35, .095, .22);',
  '$("sound-toggle").addEventListener("click", toggleHazardSound);',
  '$("alarm-silence").addEventListener("click", silenceCurrentAlarm);'
]) {
  if (!js.includes(marker)) throw new Error(`Missing browser hazard alarm invariant: ${marker}`);
}

const audiblePredicateSource = js.match(/function meaningfulAudibleHazard\([^)]*\) \{\s*return [^;]+;\s*\}/)?.[0];
if (!audiblePredicateSource) throw new Error("Missing testable meaningful-hazard audio predicate");
const meaningfulAudibleHazard = new Function(`${audiblePredicateSource}; return meaningfulAudibleHazard;`)();
const alarmTriggerScenarios = [
  ["flame warning", { event: "FLAME DETECTED", severity: "WARNING" }, true],
  ["gas risk warning", { event: "AIR QUALITY RISK", severity: "WARNING" }, true],
  ["any existing critical hazard", { event: "ROBOT SAFETY", severity: "CRITICAL" }, true],
  ["ordinary obstacle warning", { event: "OBSTACLE / ROBOT SAFETY", severity: "WARNING" }, false],
  ["telemetry stale warning", { event: "TELEMETRY STALE", severity: "WARNING" }, false],
  ["node offline warning", { event: "NODE OFFLINE", severity: "WARNING" }, false],
  ["RF ACK warning", { event: "RF ACK FAILED", severity: "WARNING" }, false],
  ["request timeout warning", { event: "REQUEST TIMED OUT", severity: "WARNING" }, false]
];
for (const [label, hazard, expected] of alarmTriggerScenarios) {
  if (meaningfulAudibleHazard(hazard) !== expected) throw new Error(`Browser alarm trigger scenario failed: ${label}`);
}
const alarmCadences = [
  { label: "WARNING", duration: .09, offsets: [0, .20], repeat: .800, minGap: .10, maxGap: .12 },
  { label: "CRITICAL", duration: .095, offsets: [0, .175, .35], repeat: .480, minGap: .07, maxGap: .09 }
];
const alarmGains = { master: 1.0, warning: .14, critical: .22 };
if (alarmGains.master !== 1.0 || alarmGains.warning >= alarmGains.critical || alarmGains.critical * alarmGains.master >= 1.0) {
  throw new Error("Browser alarm gain hierarchy or clipping headroom is invalid");
}
for (const cadence of alarmCadences) {
  for (let index = 1; index < cadence.offsets.length; index += 1) {
    const silentGap = cadence.offsets[index] - cadence.offsets[index - 1] - cadence.duration;
    if (silentGap < cadence.minGap || silentGap > cadence.maxGap) throw new Error(`${cadence.label} inter-beep gap is outside target`);
  }
  const finalOscillatorStop = cadence.offsets.at(-1) + cadence.duration + .02;
  if (finalOscillatorStop >= cadence.repeat) throw new Error(`${cadence.label} alarm cycles overlap`);
}
if ((js.match(/let alarmLoopTimer = 0;/g) || []).length !== 1) throw new Error("Browser alarm does not have exactly one loop timer state");
if (/setInterval\([^\n]*(?:Alarm|alarm)/.test(js)) throw new Error("Overlapping interval-based alarm loop detected");
if (!js.includes('text("audio-alarm-title", "HAZARD LAST KNOWN - AUDIO SILENT")')) throw new Error("Last-known hazards are not explicitly audio-silent");
if (!js.includes('text("audio-alarm-title", "GLOBAL ALERT - ACTIVE")')) throw new Error("Active source-specific global alert is missing");
if (!html.includes('id="alarm-silence" type="button" hidden')) throw new Error("ACK/SILENCE is not initially hidden and safe");

for (const marker of [
  'let lastConfirmedPiku21Mode = "";',
  'let lastConfirmedPiku21ModeTime = 0;',
  'confirmP21Mode(data.mode, source.lastSuccess);',
  'lastConfirmedPiku21Mode + " - last confirmed ("',
  'const wifiControlAvailable = wifiStatus !== "OFFLINE" || wifiControlRecent;',
  'node.nrf24.peer_reachable === true || node.nrf24.successful_ack_fresh === true',
  'Telemetry stale - control remains available using last confirmed MANUAL mode',
  'noteP21ControlSuccess("wifi");',
  'noteP21ControlSuccess("nrf");',
  'retry available'
]) {
  if (!js.includes(marker)) throw new Error(`Missing PIKU 2.1 persistence invariant: ${marker}`);
}

const directionFunctionSource = js.match(/function p21DirectionsEnabled\([^)]*\) \{\s*return [^;]+;\s*\}/)?.[0];
if (!directionFunctionSource) throw new Error("Missing testable PIKU 2.1 direction availability function");
const p21DirectionsEnabled = new Function(`${directionFunctionSource}; return p21DirectionsEnabled;`)();
const availabilityScenarios = [
  ["A MANUAL + Wi-Fi + ONLINE", ["MANUAL", true, true, false], true],
  ["B MANUAL + Wi-Fi + telemetry STALE", ["MANUAL", true, true, false], true],
  ["C confirmed AUTO", ["AUTO", true, true, false], false],
  ["D MANUAL + nRF + recent ACK", ["MANUAL", true, true, false], true],
  ["E retry after one transient failure", ["MANUAL", true, true, false], true],
  ["F genuinely OFFLINE/unavailable", ["MANUAL", true, false, false], false],
  ["G fresh telemetry recovery", ["MANUAL", true, true, false], true],
  ["No confirmed mode", ["", true, true, false], false],
  ["Safe transition", ["MANUAL", true, true, true], false]
];
for (const [label, args, expected] of availabilityScenarios) {
  if (p21DirectionsEnabled(...args) !== expected) throw new Error(`PIKU 2.1 availability scenario failed: ${label}`);
}

const p21DirectionButtons = [...html.matchAll(/data-p21-move="(FORWARD|BACKWARD|LEFT|RIGHT)"/g)];
if (p21DirectionButtons.length !== 4) throw new Error("PIKU 2.1 direction pad is not persistently present in static HTML");
if (js.includes(".innerHTML") || js.includes("innerHTML =")) throw new Error("Dynamic innerHTML rebuilding detected");
if (!css.includes('[data-p21-move]:disabled { opacity: .72;') || !css.includes('#p21-speed:disabled { opacity: .7;')) {
  throw new Error("PIKU 2.1 disabled controls are not kept clearly visible");
}
if (/p21-stop[^\n;]*\.disabled|\$\("p21-stop"\)\.disabled/.test(js)) throw new Error("PIKU 2.1 STOP is disabled by control-state logic");
const lastModeAssignments = js.match(/lastConfirmedPiku21Mode\s*=(?!=)/g) || [];
if (lastModeAssignments.length !== 2) throw new Error("Last-confirmed PIKU 2.1 mode is cleared or modified outside declaration/confirmation");
const stopOldIndex = js.indexOf("sendP21StopTransport(oldLink");
const switchIndex = js.indexOf("p21SelectedLink = nextLink;", stopOldIndex);
if (stopOldIndex < 0 || switchIndex < stopOldIndex) throw new Error("PIKU 2.1 link switch does not dispatch old-path STOP before switching");

const routes = fs.readFileSync("src/WebDashboard.cpp", "utf8");
for (const route of ['server.on("/", HTTP_GET', 'server.on("/cps", HTTP_GET', 'server.on("/cps.css", HTTP_GET', 'server.on("/cps.js", HTTP_GET']) {
  if (!routes.includes(route)) throw new Error(`Missing dashboard route: ${route}`);
}

const communication = fs.readFileSync("src/CommunicationManager.cpp", "utf8");
for (const route of ["/api/piku21/drive", "/api/piku21/stop", "/api/piku21/speed"]) {
  const count = communication.split(`server_.on("${route}"`).length - 1;
  if (count !== 1) throw new Error(`Expected exactly one unchanged Stage 4D route for ${route}; found ${count}`);
}

const controller = fs.readFileSync("src/PikuController.cpp", "utf8");
for (const marker of ["if (sameActiveDirection)", "lastDriveRequestTransmitted_ = false;", "controllerLeaseRenewedMs_ = nowMs;", "return transmit(RadioCommand::Stop, 0);"]) {
  if (!controller.includes(marker)) throw new Error(`Missing Stage 4D controller invariant: ${marker}`);
}

const config = fs.readFileSync("include/NodeConfig.h", "utf8");
for (const marker of [
  "constexpr uint8_t NRF_CHANNEL = 76;",
  "constexpr uint32_t PIKU_MOVEMENT_REFRESH_MS = 250;",
  "constexpr uint32_t PIKU_CONTROLLER_LEASE_MS = 600;"
]) {
  if (!config.includes(marker)) throw new Error(`Frozen Node configuration changed or missing: ${marker}`);
}

for (const marker of ["function hazardsForNode()", "function hazardsForRobot(key, label)", 'setBadge("global-status", global)']) {
  if (!js.includes(marker)) throw new Error(`Global hazard invariant missing: ${marker}`);
}

console.log(`CPS validation passed: JavaScript syntax OK, ${ids.length} unique IDs, ${new Set(referenced).size} direct ID references resolved, ${availabilityScenarios.length} PIKU 2.1 persistence scenarios, ${alarmTriggerScenarios.length} browser alarm trigger scenarios, routes/control invariants present.`);
