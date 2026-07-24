#include <Servo.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include <ESP8266WebServer.h>

const char* ssid = "Xiaomi_4C69";
const char* password = "88888888";

const int NUM_SERVOS = 8;
Servo myServos[NUM_SERVOS];

int servoPins[NUM_SERVOS] = {D1, D2, D3, D4, D5, D6, D7, D8}; 

ESP8266WebServer server(80);
String webLog = "";

void addLog(String msg) {
  Serial.println(msg);
  webLog = msg + "<br>" + webLog;
  if (webLog.length() > 2000) webLog = webLog.substring(0, 2000);
}

enum Action { STOP, FORWARD, BACKWARD, LEFT, RIGHT, INTIMIDATE, FOLD, WAVE, PAUSE, STEP_FORWARD };
Action currentAction = STOP;
int gaitStep = 0;
unsigned long lastGaitTime = 0;
unsigned long gaitSpeed = 120; 

const int H_CENTER = 90;
const int K_CENTER = 90;
const int H_SWING = 30; 
const int K_LIFT = 30;  
const int SAFE_MIN = 15;  // 角度安全下限 (避免打到內部齒輪極限)
const int SAFE_MAX = 165; // 角度安全上限 (避免打到內部齒輪極限)

void safeWrite(int index, int angle) {
  if (angle < SAFE_MIN) angle = SAFE_MIN;
  if (angle > SAFE_MAX) angle = SAFE_MAX;
  myServos[index].write(angle);
}

void setLegs(int fl_h, int fl_k, int fr_h, int fr_k, int bl_h, int bl_k, int br_h, int br_k) {
  safeWrite(0, fl_h); safeWrite(1, fl_k);
  safeWrite(2, fr_h); safeWrite(3, fr_k);
  safeWrite(4, bl_h); safeWrite(5, bl_k);
  safeWrite(6, br_h); safeWrite(7, br_k);
}

void updateGait() {
  if (currentAction == STOP || currentAction == PAUSE || currentAction == STEP_FORWARD) return;
  
  if (millis() - lastGaitTime > gaitSpeed) {
    lastGaitTime = millis();
    
    // 針對不同的動作設計步態循環
    if (currentAction == WAVE) {
      if (gaitStep < 2) gaitStep++;          // -1->0, 0->1, 1->2
      else if (gaitStep == 2) gaitStep = 3;  // 往前擺動
      else if (gaitStep == 3) gaitStep = 2;  // 往後擺動 (2與3之間無限循環揮手)
    } else if (currentAction == INTIMIDATE || currentAction == FOLD) {
      gaitStep++;
    } else {
      gaitStep = (gaitStep + 1) % 10; // 走路動作改為 10 步分解循環 (一次只動一隻腳！)
    }
    
    // --- 髖關節 (Hip) 鏡像校正 ---
    // 根據您最新的交叉測試結果，我們終於找出四顆髖關節真正的物理安裝對應關係了！
    // 左側 (Left)：60 是往前，120 是往後
    // 右側 (Right)：120 是往前，60 是往後
    int L_hF = H_CENTER - H_SWING; // 60
    int L_hB = H_CENTER + H_SWING; // 120
    int R_hF = H_CENTER + H_SWING; // 120
    int R_hB = H_CENTER - H_SWING; // 60

    // --- 膝關節 (Knee) 校正 ---
    // 破案了！所有的膝關節安裝方向其實是「一致」的！
    // 無論是哪一隻腳，數字變小 (-) 都是抬腳/收縮，數字變大 (+) 都是踩地/伸直
    int N_kU = K_CENTER - 30; // 抬腳 (60度)
    int N_kD = K_CENTER;      // 踩地 (90度)
    int I_kU = N_kU; // 不再反轉，統一使用相同的抬腳邏輯
    int I_kD = N_kD; // 不再反轉，統一使用相同的踩地邏輯

    // 正確語意化的步態邏輯 (10步極致穩定爬行步態：一次只動一隻腳，最後一起推動身體)
    if (currentAction == FORWARD) {
      if (gaitStep == 0) setLegs(L_hF, N_kU, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD); // 抬起 FL 往前
      if (gaitStep == 1) setLegs(L_hF, N_kD, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD); // 踩下 FL
      if (gaitStep == 2) setLegs(L_hF, N_kD, R_hB, I_kD, L_hB, I_kD, R_hF, N_kU); // 抬起 BR 往前
      if (gaitStep == 3) setLegs(L_hF, N_kD, R_hB, I_kD, L_hB, I_kD, R_hF, N_kD); // 踩下 BR
      if (gaitStep == 4) setLegs(L_hF, N_kD, R_hF, I_kU, L_hB, I_kD, R_hF, N_kD); // 抬起 FR 往前
      if (gaitStep == 5) setLegs(L_hF, N_kD, R_hF, I_kD, L_hB, I_kD, R_hF, N_kD); // 踩下 FR
      if (gaitStep == 6) setLegs(L_hF, N_kD, R_hF, I_kD, L_hF, I_kU, R_hF, N_kD); // 抬起 BL 往前
      if (gaitStep == 7) setLegs(L_hF, N_kD, R_hF, I_kD, L_hF, I_kD, R_hF, N_kD); // 踩下 BL
      if (gaitStep == 8) setLegs(L_hB, N_kD, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD); // 四腳著地，一起把身體往前推！
      if (gaitStep == 9) setLegs(L_hB, N_kD, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD); // 穩定重心
    } 
    else if (currentAction == BACKWARD) {
      if (gaitStep == 0) setLegs(L_hB, N_kU, R_hF, I_kD, L_hF, I_kD, R_hF, N_kD); 
      if (gaitStep == 1) setLegs(L_hB, N_kD, R_hF, I_kD, L_hF, I_kD, R_hF, N_kD); 
      if (gaitStep == 2) setLegs(L_hB, N_kD, R_hF, I_kD, L_hF, I_kD, R_hB, N_kU); 
      if (gaitStep == 3) setLegs(L_hB, N_kD, R_hF, I_kD, L_hF, I_kD, R_hB, N_kD); 
      if (gaitStep == 4) setLegs(L_hB, N_kD, R_hB, I_kU, L_hF, I_kD, R_hB, N_kD); 
      if (gaitStep == 5) setLegs(L_hB, N_kD, R_hB, I_kD, L_hF, I_kD, R_hB, N_kD); 
      if (gaitStep == 6) setLegs(L_hB, N_kD, R_hB, I_kD, L_hB, I_kU, R_hB, N_kD); 
      if (gaitStep == 7) setLegs(L_hB, N_kD, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD); 
      if (gaitStep == 8) setLegs(L_hF, N_kD, R_hF, I_kD, L_hF, I_kD, R_hF, N_kD); // 往後推
      if (gaitStep == 9) setLegs(L_hF, N_kD, R_hF, I_kD, L_hF, I_kD, R_hF, N_kD); 
    }
    else if (currentAction == LEFT) { 
      if (gaitStep == 0) setLegs(L_hB, N_kU, R_hB, I_kD, L_hF, I_kD, R_hB, N_kD);
      if (gaitStep == 1) setLegs(L_hB, N_kD, R_hB, I_kD, L_hF, I_kD, R_hB, N_kD);
      if (gaitStep == 2) setLegs(L_hB, N_kD, R_hB, I_kD, L_hF, I_kD, R_hF, N_kU);
      if (gaitStep == 3) setLegs(L_hB, N_kD, R_hB, I_kD, L_hF, I_kD, R_hF, N_kD);
      if (gaitStep == 4) setLegs(L_hB, N_kD, R_hF, I_kU, L_hF, I_kD, R_hF, N_kD);
      if (gaitStep == 5) setLegs(L_hB, N_kD, R_hF, I_kD, L_hF, I_kD, R_hF, N_kD);
      if (gaitStep == 6) setLegs(L_hB, N_kD, R_hF, I_kD, L_hB, I_kU, R_hF, N_kD);
      if (gaitStep == 7) setLegs(L_hB, N_kD, R_hF, I_kD, L_hB, I_kD, R_hF, N_kD);
      if (gaitStep == 8) setLegs(L_hF, N_kD, R_hB, I_kD, L_hF, I_kD, R_hB, N_kD); // 左轉推
      if (gaitStep == 9) setLegs(L_hF, N_kD, R_hB, I_kD, L_hF, I_kD, R_hB, N_kD);
    }
    else if (currentAction == RIGHT) { 
      if (gaitStep == 0) setLegs(L_hF, N_kU, R_hF, I_kD, L_hB, I_kD, R_hF, N_kD);
      if (gaitStep == 1) setLegs(L_hF, N_kD, R_hF, I_kD, L_hB, I_kD, R_hF, N_kD);
      if (gaitStep == 2) setLegs(L_hF, N_kD, R_hF, I_kD, L_hB, I_kD, R_hB, N_kU);
      if (gaitStep == 3) setLegs(L_hF, N_kD, R_hF, I_kD, L_hB, I_kD, R_hB, N_kD);
      if (gaitStep == 4) setLegs(L_hF, N_kD, R_hB, I_kU, L_hB, I_kD, R_hB, N_kD);
      if (gaitStep == 5) setLegs(L_hF, N_kD, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD);
      if (gaitStep == 6) setLegs(L_hF, N_kD, R_hB, I_kD, L_hF, I_kU, R_hB, N_kD);
      if (gaitStep == 7) setLegs(L_hF, N_kD, R_hB, I_kD, L_hF, I_kD, R_hB, N_kD);
      if (gaitStep == 8) setLegs(L_hB, N_kD, R_hF, I_kD, L_hB, I_kD, R_hF, N_kD); // 右轉推
      if (gaitStep == 9) setLegs(L_hB, N_kD, R_hF, I_kD, L_hB, I_kD, R_hF, N_kD);
    }
    else if (currentAction == INTIMIDATE) {
      int N_kCrouch = K_CENTER - 40; int I_kCrouch = K_CENTER + 40;
      int N_kStand  = K_CENTER + 20; int I_kStand  = K_CENTER - 20;
      
      if (gaitStep == 0) setLegs(H_CENTER, N_kCrouch, H_CENTER, I_kCrouch, H_CENTER, I_kCrouch, H_CENTER, N_kCrouch); 
      if (gaitStep == 1) setLegs(H_CENTER, N_kCrouch, H_CENTER, I_kCrouch, H_CENTER, I_kCrouch, H_CENTER, N_kCrouch); 
      if (gaitStep == 2) setLegs(H_CENTER, N_kStand,  H_CENTER, I_kStand,  H_CENTER, I_kStand,  H_CENTER, N_kStand);  
      if (gaitStep == 3) {
         setLegs(H_CENTER, N_kStand,  H_CENTER, I_kStand,  H_CENTER, I_kStand,  H_CENTER, N_kStand);
         currentAction = FOLD; 
      }
    }
    else if (currentAction == FOLD) { 
      int N_kFold = K_CENTER - 70; 
      int I_kFold = K_CENTER + 70; 
      setLegs(H_CENTER, N_kFold, H_CENTER, I_kFold, H_CENTER, I_kFold, H_CENTER, N_kFold);
    }
    else if (currentAction == WAVE) { 
      // 根據使用者實際在滑桿上調出的最完美平衡姿態：
      int fl_k_wave = 93;  // D2 左前膝：微撐
      int fr_k_wave = 15;  // D4 右前膝：舉到最高 (安全極限)
      int bl_k_wave = 28;  // D6 左後膝：大蹲低 (重心轉移)
      int br_k_wave = 112; // D8 右後膝：大撐高 (重心轉移)
      
      // 步驟 0：轉移重心。右前腳先「收折 (165)」避免頂到地板，讓重心能順利完全落到左後方
      if (gaitStep == 0) setLegs(H_CENTER, fl_k_wave, H_CENTER, 165,  H_CENTER, bl_k_wave, H_CENTER, br_k_wave);
      
      // 步驟 1：重心穩定後，再將右前腳舉向天空
      if (gaitStep == 1) setLegs(H_CENTER, fl_k_wave, H_CENTER, fr_k_wave, H_CENTER, bl_k_wave, H_CENTER, br_k_wave);
      
      // 步驟 2 和 3：右前腳在半空中來回擺動揮手
      if (gaitStep == 2) setLegs(H_CENTER, fl_k_wave, R_hF,     fr_k_wave, H_CENTER, bl_k_wave, H_CENTER, br_k_wave);
      if (gaitStep == 3) setLegs(H_CENTER, fl_k_wave, R_hB,     fr_k_wave, H_CENTER, bl_k_wave, H_CENTER, br_k_wave);
    }
  }
}

// 網頁原始碼 (HTML + CSS + JS)
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="zh-TW">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>四足機器人控制台</title>
<style>
body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background-color: #1e1e2e; color: #cdd6f4; margin: 0; padding: 20px; }
.container { max-width: 800px; margin: auto; background: #313244; padding: 20px; border-radius: 12px; box-shadow: 0 4px 15px rgba(0,0,0,0.5); }
h1 { text-align: center; color: #89b4fa; font-size: 28px; }
.slider-group { background: #45475a; padding: 15px; margin-bottom: 12px; border-radius: 8px; display: flex; align-items: center; gap: 15px; }
.slider-group span { min-width: 80px; font-weight: bold; font-size: 16px; }
input[type="range"] { flex-grow: 1; cursor: pointer; accent-color: #f38ba8; height: 6px; }
.log-box { background: #11111b; color: #a6e3a1; padding: 15px; border-radius: 8px; height: 200px; overflow-y: auto; font-family: 'Consolas', monospace; font-size: 14px; margin-top: 10px; line-height: 1.6; border: 1px solid #585b70; }
h2 { color: #f9e2af; margin-top: 30px; font-size: 20px; text-align: center; }
.dpad { display: grid; grid-template-columns: 80px 80px 80px; gap: 10px; justify-content: center; margin: 20px 0; }
.dpad button { width: 80px; height: 60px; border: none; border-radius: 8px; background: #89b4fa; color: #11111b; font-size: 18px; font-weight: bold; cursor: pointer; transition: 0.1s; }
.dpad button:active { background: #74c7ec; transform: scale(0.95); }
.dpad .empty { background: transparent; pointer-events: none; }
.dpad .stop { background: #f38ba8; color: white; }
.dpad .stop:active { background: #eba0ac; }
</style>
<script>
function sendAction(cmd) { fetch(`/action?cmd=${cmd}`); }
function sendAngle(pin, angle) {
    document.getElementById('val' + pin).innerText = angle + '°';
    fetch(`/set?pin=${pin}&angle=${angle}`);
}
setInterval(() => {
    fetch('/log').then(r => r.text()).then(t => { document.getElementById('logs').innerHTML = t; });
}, 1500);
</script>
</head>
<body>
<div class="container">
    <h1>🤖 四足機器人 Web 控制面板</h1>
    
    <h2>🕹️ 動作控制 (方向鍵)</h2>
    <div class="dpad">
        <button onclick="sendAction('pause')" style="background: #f5c2e7; color: #11111b; font-size: 16px;">⏸️<br>暫停</button>
        <button onclick="sendAction('forward')">⬆️<br>前進</button>
        <button onclick="sendAction('wave')" style="background: #fab387; color: #11111b; font-size: 16px;">👋<br>揮手</button>
        
        <button onclick="sendAction('left')">🔄<br>左旋轉</button>
        <button class="stop" onclick="sendAction('stop')">🧍<br>立正</button>
        <button onclick="sendAction('right')">🔄<br>右旋轉</button>
        
        <button onclick="sendAction('fold')" style="background: #a6e3a1; color: #11111b; font-size: 16px;">📦<br>收納</button>
        <button onclick="sendAction('backward')">⬇️<br>後退</button>
        <button onclick="sendAction('intimidate')" style="background: #f9e2af; color: #11111b; font-size: 16px;">🐸<br>威嚇</button>
    </div>
    
    <div style="text-align:center; margin-bottom: 20px;">
        <button onclick="sendAction('step_forward')" style="padding: 10px 20px; font-size: 16px; border-radius: 8px; border:none; background: #a6adc8; color:#11111b; cursor: pointer; font-weight:bold; box-shadow: 0 4px 6px rgba(0,0,0,0.3);">🦶 單步前進 (除錯專用)</button>
    </div>

    <h2>🔧 馬達微調 (即時同步)</h2>
    <div id="sliders"></div>
    
    <h2>📜 系統日誌 (Logs)</h2>
    <div id="logs" class="log-box">正在連線並取得日誌...</div>
</div>
<script>
    const pins = [5, 4, 0, 2, 14, 12, 13, 15]; 
    const pinNames = ['D1 (左前髖)', 'D2 (左前膝)', 'D3 (右前髖)', 'D4 (右前膝)', 'D5 (左後髖)', 'D6 (左後膝)', 'D7 (右後髖)', 'D8 (右後膝)'];
    
    let html = '';
    for(let i=0; i<8; i++){
        html += `<div class="slider-group">
            <span style="min-width: 120px;">馬達 ${pinNames[i]}</span>
            <input type="range" id="slider_${i}" min="0" max="180" value="90" onchange="sendAngle(${pins[i]}, this.value)" oninput="document.getElementById('val'+${pins[i]}).innerText = this.value + '°'">
            <span id="val${pins[i]}">90°</span>
        </div>`;
    }
    document.getElementById('sliders').innerHTML = html;

    // 即時更新滑桿數值動畫
    let isDragging = false;
    for(let i=0; i<8; i++){
        let sl = document.getElementById('slider_' + i);
        sl.addEventListener('mousedown', () => isDragging = true);
        sl.addEventListener('touchstart', () => isDragging = true);
        sl.addEventListener('mouseup', () => isDragging = false);
        sl.addEventListener('touchend', () => isDragging = false);
    }

    setInterval(() => {
        if (!isDragging) {
            fetch('/angles').then(r => r.json()).then(angles => {
                for(let i=0; i<8; i++) {
                    let sl = document.getElementById('slider_' + i);
                    if(sl && angles[i] !== undefined) {
                        sl.value = angles[i];
                        document.getElementById('val' + pins[i]).innerText = angles[i] + '°';
                    }
                }
            }).catch(e => {});
        }
    }, 200);
</script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  
  Serial.println("\nBooting");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.println("Connection Failed! Rebooting...");
    delay(5000);
    ESP.restart();
  }

  ArduinoOTA.setHostname("Quadruped-Robot-ESP8266"); 
  ArduinoOTA.begin();
  
  addLog("系統啟動，Wi-Fi 連線成功！ 網址: http://" + WiFi.localIP().toString());
  addLog("馬達校準開始！將所有馬達轉至 90 度...");
  
  for (int i = 0; i < NUM_SERVOS; i++) {
    myServos[i].attach(servoPins[i], 500, 2400); 
    safeWrite(i, 90);
    delay(50); 
  }
  
  addLog("所有馬達校準完成！");

  server.on("/", HTTP_GET, []() { server.send(200, "text/html", index_html); });
  server.on("/log", HTTP_GET, []() { server.send(200, "text/html", webLog); });

  // 獲取所有馬達即時角度
  server.on("/angles", HTTP_GET, []() {
    String json = "[";
    for(int i=0; i<NUM_SERVOS; i++) {
      json += String(myServos[i].read());
      if(i < NUM_SERVOS - 1) json += ",";
    }
    json += "]";
    server.send(200, "application/json", json);
  });

  server.on("/set", HTTP_GET, []() {
    if (server.hasArg("pin") && server.hasArg("angle")) {
      int pin = server.arg("pin").toInt();
      int angle = server.arg("angle").toInt();
      for (int i = 0; i < NUM_SERVOS; i++) {
        if (servoPins[i] == pin) {
          if (!myServos[i].attached()) {
            myServos[i].attach(servoPins[i], 500, 2400); // 若處於放鬆狀態，重新綁定
          }
          safeWrite(i, angle);
          addLog("單點指令：GPIO " + String(pin) + " -> " + String(angle) + "° (受保護範圍限制)");
          server.send(200, "text/plain", "OK");
          return;
        }
      }
      server.send(400, "text/plain", "Error: Pin not found");
    }
  });

  server.on("/action", HTTP_GET, []() {
    if (server.hasArg("cmd")) {
      String cmd = server.arg("cmd");
      
      // 如果不是暫停，確保所有馬達都處於啟動狀態
      if (cmd != "pause") {
        for(int i=0; i<NUM_SERVOS; i++) {
          if (!myServos[i].attached()) {
            myServos[i].attach(servoPins[i], 500, 2400);
          }
        }
      }

      if (cmd == "forward") { currentAction = FORWARD; addLog("執行動作：前進 ⬆️"); }
      else if (cmd == "backward") { currentAction = BACKWARD; addLog("執行動作：後退 ⬇️"); }
      else if (cmd == "left") { currentAction = LEFT; addLog("執行動作：左旋轉 🔄"); }
      else if (cmd == "right") { currentAction = RIGHT; addLog("執行動作：右旋轉 🔄"); }
      else if (cmd == "intimidate") { currentAction = INTIMIDATE; addLog("執行動作：威嚇 (深蹲起立) 🐸"); }
      else if (cmd == "fold") { currentAction = FOLD; addLog("執行動作：收納 (折疊) 📦"); }
      else if (cmd == "wave") { currentAction = WAVE; addLog("執行動作：揮手打招呼 👋"); }
      else if (cmd == "pause") { 
        currentAction = PAUSE; 
        addLog("執行動作：暫停 (馬達脫力放鬆) ⏸️"); 
        for(int i=0; i<NUM_SERVOS; i++) {
          myServos[i].detach(); // 斷開 PWM 訊號，讓馬達放鬆
        }
      }
      else if (cmd == "step_forward") { 
        currentAction = STEP_FORWARD; 
        if (gaitStep == -1) gaitStep = 0; // 若剛切換，從第0步開始
        else gaitStep = (gaitStep + 1) % 10; // 10步分解
        
        int L_hF = H_CENTER - H_SWING; int L_hB = H_CENTER + H_SWING; 
        int R_hF = H_CENTER + H_SWING; int R_hB = H_CENTER - H_SWING; 
        int N_kU = K_CENTER - 30; int N_kD = K_CENTER;
        int I_kU = N_kU; int I_kD = N_kD; // 膝蓋全同向，不再反轉
        
        if (gaitStep == 0) setLegs(L_hF, N_kU, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD);
        if (gaitStep == 1) setLegs(L_hF, N_kD, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD);
        if (gaitStep == 2) setLegs(L_hF, N_kD, R_hB, I_kD, L_hB, I_kD, R_hF, N_kU);
        if (gaitStep == 3) setLegs(L_hF, N_kD, R_hB, I_kD, L_hB, I_kD, R_hF, N_kD);
        if (gaitStep == 4) setLegs(L_hF, N_kD, R_hF, I_kU, L_hB, I_kD, R_hF, N_kD);
        if (gaitStep == 5) setLegs(L_hF, N_kD, R_hF, I_kD, L_hB, I_kD, R_hF, N_kD);
        if (gaitStep == 6) setLegs(L_hF, N_kD, R_hF, I_kD, L_hF, I_kU, R_hF, N_kD);
        if (gaitStep == 7) setLegs(L_hF, N_kD, R_hF, I_kD, L_hF, I_kD, R_hF, N_kD);
        if (gaitStep == 8) setLegs(L_hB, N_kD, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD);
        if (gaitStep == 9) setLegs(L_hB, N_kD, R_hB, I_kD, L_hB, I_kD, R_hB, N_kD);
        
        addLog("執行動作：單步除錯前進 🦶 (步驟 " + String(gaitStep) + "/9)"); 
      }
      else if (cmd == "stop") { 
        currentAction = STOP; 
        addLog("執行動作：立正 (歸位) 🧍"); 
        setLegs(90,90, 90,90, 90,90, 90,90); 
      }
      
      // 如果不是單步執行，則將步態歸零重置
      if (cmd != "step_forward") {
        gaitStep = -1; 
        lastGaitTime = 0; 
      }
      
      server.send(200, "text/plain", "Action set: " + cmd);
    }
  });

  server.begin();
  addLog("網頁伺服器啟動成功！");
}

void loop() {
  ArduinoOTA.handle(); 
  server.handleClient(); 
  updateGait(); 
  delay(10); 
}
