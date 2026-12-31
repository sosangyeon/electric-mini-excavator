// 미니 굴착기 조종 펌웨어 (ESP32-DevKitC V4, Arduino-ESP32 코어 3.x)
// ESP32가 Wi-Fi AP를 열고, 스마트폰 브라우저에서 http://192.168.4.1 로 조종한다.
// 핀 배정은 electronics/excavator.kicad_sch 와 같다.

#include <WiFi.h>
#include <WebServer.h>

// ---- 사용자가 바꿔야 하는 값 ----
const char *AP_SSID = "MiniExcavator";
const char *AP_PASS = "change-me-1234";   // 8자 이상. 올리기 전에 바꿀 것.

// ---- 전압 제한: 모터 정격 6 V, 2셀 완충 전압 8.4 V(가정) ----
const float MOTOR_VOLTS = 6.0f;
const float BATTERY_MAX_VOLTS = 8.4f;

const uint32_t PWM_HZ = 20000;
const uint8_t PWM_BITS = 8;
const uint32_t PWM_FULL = (1u << PWM_BITS) - 1;
const uint32_t DUTY_LIMIT = (uint32_t)(PWM_FULL * MOTOR_VOLTS / BATTERY_MAX_VOLTS);

// 이 시간 동안 명령이 오지 않으면 모든 모터를 끈다.
const uint32_t COMMAND_TIMEOUT_MS = 400;

struct Motor {
  const char *name;
  uint8_t in1;
  uint8_t in2;
  bool invert;   // 조립 후 방향이 반대면 true 로 바꾼다.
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

// command: -100(역방향 최대) ~ 0(끔) ~ +100(정방향 최대)
void drive(uint8_t i, int command) {
  if (command > 100) command = 100;
  if (command < -100) command = -100;
  if (motors[i].invert) command = -command;
  uint32_t duty = DUTY_LIMIT * (uint32_t)(command < 0 ? -command : command) / 100;
  // 한쪽 입력만 PWM, 다른 쪽은 LOW. 둘 다 LOW 이면 모터는 꺼진다.
  ledcWrite(motors[i].in1, command > 0 ? duty : 0);
  ledcWrite(motors[i].in2, command < 0 ? duty : 0);
}

void stopAll() {
  for (uint8_t i = 0; i < MOTOR_COUNT; i++) drive(i, 0);
  stopped = true;
}

const char PAGE[] PROGMEM = R"HTML(<!doctype html><html lang="ko"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>미니 굴착기</title><style>
body{font-family:sans-serif;margin:12px;background:#f4f1ea;color:#222;user-select:none;-webkit-user-select:none}
.row{display:flex;align-items:center;gap:8px;margin:6px 0}.row span{flex:1}
button{font-size:18px;padding:14px 0;width:84px;border:1px solid #555;border-radius:8px;background:#fff;touch-action:none}
button.on{background:#f2b705}#stop{width:100%;background:#c0392b;color:#fff;margin-top:10px}
#state{margin-top:8px;font-size:14px}
</style></head><body>
<div class="row"><span>속도</span><input id="speed" type="range" min="10" max="100" value="60" style="flex:3"></div>
<div id="rows"></div><button id="stop">정지</button><div id="state">연결 확인 중</div>
<script>
const names=[["좌측 주행","앞","뒤"],["우측 주행","앞","뒤"],["블레이드","내림","올림"],["선회","왼쪽","오른쪽"],
["붐 스윙","밀기","당기기"],["붐","밀기","당기기"],["암","밀기","당기기"],["버킷","밀기","당기기"]];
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
 fetch("/c?v="+dir.map(d=>d*sp).join(",")).then(r=>r.text()).then(t=>{state.textContent="연결됨 "+t})
 .catch(()=>{state.textContent="연결 끊김"})},100);
</script></body></html>)HTML";

void handleRoot() { server.send_P(200, "text/html", PAGE); }

// /c?v=a,b,c,d,e,f,g,h  (각 값은 -100~100, 순서는 motors[] 와 같다)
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
  // 가장 먼저 모든 드라이버 입력을 LOW 로 둔다.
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
