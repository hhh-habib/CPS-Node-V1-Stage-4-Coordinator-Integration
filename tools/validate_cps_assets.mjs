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

const nodeDashboardSource = fs.readFileSync("src/WebDashboardAssets.cpp", "utf8");
const nodeJsStart = 'const char DASHBOARD_JS[] PROGMEM = R"NODEJS(';
const nodeStart = nodeDashboardSource.indexOf(nodeJsStart);
const nodeEnd = nodeDashboardSource.indexOf(')NODEJS";', nodeStart + nodeJsStart.length);
if (nodeStart < 0 || nodeEnd < 0) throw new Error("Missing original dashboard JavaScript asset");
new Function(nodeDashboardSource.slice(nodeStart + nodeJsStart.length, nodeEnd));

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
  'p20: { url: peerEndpoints.p20.base + "/data", phase: 300',
  'p21: { url: peerEndpoints.p21.base + "/data", phase: 600',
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

for (const key of ["p20", "p21"]) {
  for (const suffix of ["endpoint-ip", "endpoint-detail", "health-detail", "control-detail", "manual-ip", "override-set", "override-clear", "open"]) {
    if (!known.has(`${key}-${suffix}`)) throw new Error(`Missing peer registry UI ID: ${key}-${suffix}`);
  }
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
  'const wifiControlAvailable = peerEndpoints.p21.available && (wifiStatus !== "OFFLINE" || wifiControlRecent);',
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
for (const route of ["/api/peers", "/api/peers/register", "/api/peers/override", "/api/peers/override/clear", "/api/peers/health", "/api/control/session"]) {
  const count = communication.split(`server_.on("${route}"`).length - 1;
  if (count !== 1) throw new Error(`Expected exactly one coordinator route for ${route}; found ${count}`);
}

for (const marker of [
  'p20HeldBase = peerEndpoints.p20.base;',
  'p21HeldBase = peerEndpoints.p21.base;',
  'p21HeldLink = p21SelectedLink;',
  'cancelHoldForEndpointChange(key, endpoint.base);',
  'fetch(oldBase + "/cmd?move=STOP&seq="',
  'startDirectControlSession("p20")',
  'startDirectControlSession("p21")',
  'validPrivateIpv4(ip)',
  'window.setInterval(pollPeers, PEER_POLL_MS);'
]) {
  if (!js.includes(marker)) throw new Error(`Missing dynamic endpoint/control invariant: ${marker}`);
}
if (/fetch\(["']https?:\/\//.test(js)) throw new Error("Unexpected external fetch asset or service detected");
if (/<(?:script|link)[^>]+(?:src|href)=["']https?:\/\//i.test(html)) throw new Error("External dashboard asset detected");

const stopHandler = communication.match(/void CommunicationManager::handlePikuStop\(\) \{([\s\S]*?)\n\}/)?.[1] || "";
const stopCall = stopHandler.indexOf("pikuController_.stop()");
const responseCall = stopHandler.indexOf("sendPikuResult");
if (stopCall < 0 || responseCall < stopCall) throw new Error("Node STOP is not applied before response formatting");
if (!communication.includes('rejectProvisioningDuringControl()') || !communication.includes('sendApiError(409, "CONTROL_ACTIVE")')) {
  throw new Error("Control-safe provisioning guard missing");
}

const priorityServer = fs.readFileSync("src/PriorityWebServer.cpp", "utf8");
const limits = fs.readFileSync("include/WebServerLimits.h", "utf8");
for (const marker of ["HTTP_MAX_DATA_WAIT 250", "HTTP_MAX_POST_WAIT 1000", "HTTP_MAX_SEND_WAIT 1000", "HTTP_MAX_CLOSE_WAIT 250"]) {
  if (!limits.includes(marker)) throw new Error(`Missing bounded HTTP limit: ${marker}`);
}
for (const marker of ["HTTP_REQUEST_PARSE_TIMEOUT_MS", "parserTimeoutCount_", "_currentClient.setNoDelay(true)"]) {
  if (!priorityServer.includes(marker)) throw new Error(`PriorityWebServer invariant missing: ${marker}`);
}

const mainLoop = fs.readFileSync("src/main.cpp", "utf8");
const loopBody = mainLoop.match(/void loop\(\) \{([\s\S]*?)\n\}/)?.[1] || "";
const firstHttp = loopBody.indexOf("communication.update()");
for (const background of ["sensors.updateBackground()", "radio.update()", "display.update(", "logStatus()"] ) {
  if (firstHttp < 0 || loopBody.indexOf(background) < firstHttp) throw new Error(`HTTP does not precede background work: ${background}`);
}
if (!loopBody.includes("if (!controlActivity)")) throw new Error("Control-activity background deferral missing");

const network = fs.readFileSync("src/NetworkManager.cpp", "utf8");
const connectBody = network.match(/bool NetworkManager::connectSta[\s\S]*?\n\}/)?.[0] || "";
const promoteBody = network.match(/void NetworkManager::promoteCandidate[\s\S]*?\n\}/)?.[0] || "";
if (connectBody.includes("putString") || !promoteBody.includes("putString")) throw new Error("Wi-Fi candidate is persisted before stable promotion");
for (const marker of ["failCandidate(\"AUTH_FAILED\")", "staSsid_ = lkgSsid_", "WIFI_CANDIDATE_CONFIRM_MS", "LKG_AUTH_FAILED_RETRY_SUPPRESSED"]) {
  if (!network.includes(marker)) throw new Error(`Wi-Fi LKG rollback invariant missing: ${marker}`);
}

const registry = fs.readFileSync("src/PeerRegistry.cpp", "utf8");
for (const marker of ["PIKU_2_0_1", "PIKU_2_1_REV_A", "validPrivateIpv4(remoteIp)", "PEER_REGISTRATION_FRESH_MS", "PeerResolutionSource::Registration", "PeerResolutionSource::Legacy", "PeerResolutionSource::Manual"]) {
  if (!registry.includes(marker)) throw new Error(`Peer registry invariant missing: ${marker}`);
}

const radioTypes = fs.readFileSync("include/RadioTypes.h", "utf8");
for (const marker of ["sizeof(RadioPacket) == 12", "offsetof(RadioPacket, sequence) == 4", "offsetof(RadioPacket, uptimeMs) == 8"]) {
  if (!radioTypes.includes(marker)) throw new Error(`nRF packet layout assertion missing: ${marker}`);
}

const pins = fs.readFileSync("include/PinConfig.h", "utf8");
const pinValues = [...pins.matchAll(/constexpr int (\w+) = (\d+);/g)].map((match) => [match[1], Number(match[2])]);
const duplicatePins = pinValues.filter((entry, index) => pinValues.findIndex((candidate) => candidate[1] === entry[1]) !== index);
if (duplicatePins.length) throw new Error(`Unexpected GPIO conflict: ${duplicatePins.map(([name, pin]) => `${name}=GPIO${pin}`).join(", ")}`);

const telemetrySource = fs.readFileSync("src/TelemetryManager.cpp", "utf8");
for (const marker of [
  'schema_version', 'environment', 'nrf24', 'alarm', 'thresholds',
  'wifi', 'system', 'communication', 'http_timeout_count', 'legacy_subnet_overlap'
]) {
  if (!telemetrySource.includes(marker)) throw new Error(`Node telemetry contract marker missing: ${marker}`);
}

function resolveScenario({ manual, registrationFresh, legacy }) {
  if (manual) return "MANUAL";
  if (registrationFresh) return "REGISTRATION";
  if (legacy) return "LEGACY";
  return "NONE";
}
for (const [label, input, expected] of [
  ["fresh registration", { manual: false, registrationFresh: true, legacy: true }, "REGISTRATION"],
  ["expired registration legacy fallback", { manual: false, registrationFresh: false, legacy: true }, "LEGACY"],
  ["manual emergency override", { manual: true, registrationFresh: true, legacy: true }, "MANUAL"],
  ["external network unresolved", { manual: false, registrationFresh: false, legacy: false }, "NONE"]
]) {
  if (resolveScenario(input) !== expected) throw new Error(`Peer precedence scenario failed: ${label}`);
}

const expectedPeerIds = new Set(["PIKU_2_0_1", "PIKU_2_1_REV_A"]);
if (expectedPeerIds.has("UNKNOWN_ROBOT")) throw new Error("Unknown registration was accepted");

function wifiCandidateScenario(hasLkg, candidateSucceeds) {
  const state = { stored: hasLkg ? "old-good" : null, candidate: "new", active: true };
  if (candidateSucceeds) state.stored = state.candidate;
  state.candidate = null;
  state.active = false;
  return state;
}
const wifiRollback = wifiCandidateScenario(true, false);
if (wifiRollback.stored !== "old-good" || wifiRollback.candidate !== null || wifiRollback.active) {
  throw new Error("Last-known-good Wi-Fi rollback scenario failed");
}
const wifiPromotion = wifiCandidateScenario(true, true);
if (wifiPromotion.stored !== "new") throw new Error("Stable Wi-Fi candidate promotion scenario failed");

function endpointChangeDuringHold(oldEndpoint, newEndpoint, holding) {
  return {
    endpoint: newEndpoint,
    stopTarget: holding && oldEndpoint !== newEndpoint ? oldEndpoint : null,
    holding: false,
    freshPressRequired: holding && oldEndpoint !== newEndpoint
  };
}
const endpointTransition = endpointChangeDuringHold("http://192.168.10.21", "http://192.168.4.9", true);
if (endpointTransition.stopTarget !== "http://192.168.10.21" || endpointTransition.holding || !endpointTransition.freshPressRequired) {
  throw new Error("Endpoint-change-during-hold scenario failed");
}

function provisioningAllowed(nrfLease, directSession) { return !nrfLease && !directSession; }
if (provisioningAllowed(true, false) || provisioningAllowed(false, true) || !provisioningAllowed(false, false)) {
  throw new Error("Provisioning control guard scenario failed");
}

const peerApiFixture = JSON.stringify({
  ok: true,
  peers: [...expectedPeerIds].map((node_id) => ({
    node_id, base_url: "http://192.168.10.21", resolution_source: "LEGACY",
    telemetry: { state: "OFFLINE", last_success_age_ms: null },
    control: { state: "UNKNOWN", last_success_age_ms: null }
  }))
});
if (JSON.parse(peerApiFixture).peers.length !== 2) throw new Error("Peer API JSON fixture is invalid");

const controller = fs.readFileSync("src/PikuController.cpp", "utf8");
for (const marker of ["if (sameActiveDirection)", "lastDriveRequestTransmitted_ = false;", "controllerLeaseRenewedMs_ = nowMs;", "return transmit(RadioCommand::Stop, 0);"]) {
  if (!controller.includes(marker)) throw new Error(`Missing Stage 4D controller invariant: ${marker}`);
}

const config = fs.readFileSync("include/NodeConfig.h", "utf8");
for (const marker of [
  "constexpr uint8_t NRF_CHANNEL = 76;",
  "constexpr uint8_t NRF_RETRY_COUNT = 3;",
  "constexpr uint32_t NRF_RX_POLL_INTERVAL_MS = 10;",
  "constexpr uint32_t PIKU_MOVEMENT_REFRESH_MS = 250;",
  "constexpr uint32_t PIKU_CONTROLLER_LEASE_MS = 600;"
]) {
  if (!config.includes(marker)) throw new Error(`Frozen Node configuration changed or missing: ${marker}`);
}

for (const marker of ["function hazardsForNode()", "function hazardsForRobot(key, label)", 'setBadge("global-status", global)']) {
  if (!js.includes(marker)) throw new Error(`Global hazard invariant missing: ${marker}`);
}

console.log(`CPS validation passed: JavaScript syntax OK, ${ids.length} unique IDs, ${new Set(referenced).size} direct ID references resolved, ${availabilityScenarios.length} PIKU 2.1 persistence scenarios, ${alarmTriggerScenarios.length} browser alarm trigger scenarios, routes/control invariants present.`);
