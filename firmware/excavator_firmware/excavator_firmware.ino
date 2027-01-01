// Mini excavator control firmware (ESP32-DevKitC V4, Arduino-ESP32 core 3.x)
// The ESP32 opens a Wi-Fi AP; drive it from a smartphone browser at http://192.168.4.1
// Pin assignment matches electronics/excavator.kicad_sch.

#include <WiFi.h>
#include <WebServer.h>

// ---- Values the user must change ----
const char *AP_SSID = "MiniExcavator";
const char *AP_PASS = "change-me-1234";   // 8 or more characters. Change before uploading.

// ---- Voltage limit: motors rated 6 V, 2-cell full charge 8.4 V (assumed) ----
const float MOTOR_VOLTS = 6.0f;
const float BATTERY_MAX_VOLTS = 8.4f;

const uint32_t PWM_HZ = 20000;
const uint8_t PWM_BITS = 8;
const uint32_t PWM_FULL = (1u << PWM_BITS) - 1;
const uint32_t DUTY_LIMIT = (uint32_t)(PWM_FULL * MOTOR_VOLTS / BATTERY_MAX_VOLTS);

// All motors are switched off if no command arrives within this time.
const uint32_t COMMAND_TIMEOUT_MS = 400;

struct Motor {
  const char *name;
  uint8_t in1;
  uint8_t in2;
  bool invert;   // Set to true if the motor runs backwards after assembly.
};

const uint8_t MOTOR_COUNT = 8;
Motor motors[MOTOR_COUNT] = {
  {"track_l", 32, 33, false},   // U1 A
  {"track_r", 25, 26, false},   // U1 B
  {"blade",   27, 14, false},   // U2 A
  {"slew",    13,  4, false},   // U2 B
  {"swing",   16, 17, false},   // U3 A
  {"boom",    18, 19, false},   // U3 B
  {"arm",     21, 22, false},   // U4 A
  {"bucket",  23,  5, false},   // U4 B
};

WebServer server(80);
uint32_t lastCommandMs = 0;
bool stopped = true;

// command: -100 (full reverse) .. 0 (off) .. +100 (full forward)
void drive(uint8_t i, int command) {
  if (command > 100) command = 100;
  if (command < -100) command = -100;
  if (motors[i].invert) command = -command;
  uint32_t duty = DUTY_LIMIT * (uint32_t)(command < 0 ? -command : command) / 100;
  // PWM on one input only, the other LOW. With both LOW the motor is off.
  ledcWrite(motors[i].in1, command > 0 ? duty : 0);
  ledcWrite(motors[i].in2, command < 0 ? duty : 0);
}

void stopAll() {
  for (uint8_t i = 0; i < MOTOR_COUNT; i++) drive(i, 0);
  stopped = true;
}

const char PAGE[] PROGMEM = R"HTML(<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>Mini Excavator</title><style>
body{font-family:sans-serif;margin:12px;background:#f4f1ea;color:#222;user-select:none;-webkit-user-select:none}
.row{display:flex;align-items:center;gap:8px;margin:6px 0}.row span{flex:1}
button{font-size:18px;padding:14px 0;width:84px;border:1px solid #555;border-radius:8px;background:#fff;touch-action:none}
button.on{background:#f2b705}#stop{width:100%;background:#c0392b;color:#fff;margin-top:10px}
#state{margin-top:8px;font-size:14px}
</style></head><body>
<div class="row"><span>Speed</span><input id="speed" type="range" min="10" max="100" value="60" style="flex:3"></div>
<div id="rows"></div><button id="stop">STOP</button><div id="state">Checking connection</div>
<script>
const names=[["Left track","Fwd","Back"],["Right track","Fwd","Back"],["Blade","Down","Up"],["Slew","Left","Right"],
["Boom swing","Push","Pull"],["Boom","Push","Pull"],["Arm","Push","Pull"],["Bucket","Push","Pull"]];
const dir=names.map(()=>0),rows=document.getElementById("rows"),state=document.getElementById("state");
names.forEach((n,i)=>{const r=document.createElement("div");r.className="row";
 const s=document.createElement("span");s.textContent=n[0];r.appendChild(s);
 [[n[1],1],[n[2],-1]].forEach(([t,d])=>{const b=document.createElement("button");b.textContent=t;
  const on=e=>{e.preventDefault();dir[i]=d;b.classList.add("on")};
  const off=()=>{if(dir[i]===d)dir[i]=0;b.classList.remove("on")};
  b.addEventListener("pointerdown",on);["pointerup","pointercancel","pointerleave"].forEach(k=>b.addEventListener(k,off));
  r.appendChild(b)});rows.appendChild(r)});
const allOff=()=>{dir.fill(0);document.querySelectorAll("button.on").forEach(b=>b.classList.remove("on"))};
document.getElementById("stop").addEventListener("pointerdown",allOff);
document.addEventListener("visibilitychange",()=>{if(document.hidden)allOff()});
setInterval(()=>{const sp=+document.getElementById("speed").value;
 fetch("/c?v="+dir.map(d=>d*sp).join(",")).then(r=>r.text()).then(t=>{state.textContent="Connected "+t})
 .catch(()=>{state.textContent="Disconnected"})},100);
</script></body></html>)HTML";

void handleRoot() { server.send_P(200, "text/html", PAGE); }

// /c?v=a,b,c,d,e,f,g,h  (each value -100..100, same order as motors[])
void handleCommand() {
  String v = server.arg("v");
  int values[MOTOR_COUNT];
  int start = 0;
  for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
    int comma = v.indexOf(',', start);
    bool last = (i == MOTOR_COUNT - 1);
    if ((comma < 0) != last) { server.send(400, "text/plain", "bad"); return; }
    values[i] = (last ? v.substring(start) : v.substring(start, comma)).toInt();
    start = comma + 1;
  }
  for (uint8_t i = 0; i < MOTOR_COUNT; i++) drive(i, values[i]);
  lastCommandMs = millis();
  stopped = false;
  server.send(200, "text/plain", "ok");
}

void setup() {
  // First of all, set every driver input LOW.
  for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
    pinMode(motors[i].in1, OUTPUT); digitalWrite(motors[i].in1, LOW);
    pinMode(motors[i].in2, OUTPUT); digitalWrite(motors[i].in2, LOW);
  }
  for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
    ledcAttach(motors[i].in1, PWM_HZ, PWM_BITS);
    ledcAttach(motors[i].in2, PWM_HZ, PWM_BITS);
  }
  stopAll();

  WiFi.softAP(AP_SSID, AP_PASS);
  server.on("/", handleRoot);
  server.on("/c", handleCommand);
  server.begin();
}

void loop() {
  server.handleClient();
  if (!stopped && millis() - lastCommandMs > COMMAND_TIMEOUT_MS) stopAll();
}
