#include <ESP32Servo.h>

#define MAX_SERVOS 16
Servo servos[MAX_SERVOS];
int activePins[MAX_SERVOS];
int servoCount = 0;

void setup() {
  Serial.begin(115200);
  
  // ESP32Servo 函式庫需要分配 PWM 計時器
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  
  Serial.println("Robot Ready! Waiting for commands...");
}

void loop() {
  // 檢查是否有來自電腦的指令
  if (Serial.available() > 0) {
    // 讀取指令，直到遇到換行符號
    String data = Serial.readStringUntil('\n');
    data.trim();
    
    // 指令格式範例: "P13A90" (Pin 13 轉到 90 度)
    if (data.startsWith("P") && data.indexOf("A") > 0) {
      int aIndex = data.indexOf("A");
      int pin = data.substring(1, aIndex).toInt();
      int angle = data.substring(aIndex + 1).toInt();
      
      // 尋找這個腳位是否已經啟用過
      int sIndex = -1;
      for (int i = 0; i < servoCount; i++) {
        if (activePins[i] == pin) {
          sIndex = i;
          break;
        }
      }
      
      // 如果還沒啟用過，就把它加進清單並綁定
      if (sIndex == -1 && servoCount < MAX_SERVOS) {
        sIndex = servoCount;
        servos[sIndex].setPeriodHertz(50);
        servos[sIndex].attach(pin, 500, 2400);
        activePins[sIndex] = pin;
        servoCount++;
      }
      
      // 控制馬達轉動
      if (sIndex != -1) {
        servos[sIndex].write(angle);
        Serial.print("Moved Pin ");
        Serial.print(pin);
        Serial.print(" to ");
        Serial.println(angle);
      }
    }
  }
}
