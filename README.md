# 🐶 機器狗超簡單使用手冊 / Super Simple Robot Dog Guide

歡迎來到四足機器狗的世界！這是一隻可以用手機或電腦控制的超可愛機器狗。只要連上 Wi-Fi，你就能指揮它前進、後退、甚至揮手打招呼！
Welcome to the world of the Quadruped Robot Dog! This is a super cute robot dog you can control with your phone or computer. Just connect to its Wi-Fi, and you can command it to walk, reverse, or even wave hello!

---

## ⚡ 電路圖與接線 / Circuit & Wiring

把馬達的線插到 NodeMCU (ESP8266) 開發板上對應的腳位：
Plug the servo motor wires into the corresponding pins on the NodeMCU board:

### 🐾 馬達接腳對應表 (Pin Mapping)
| 腳位 (Pin) | 控制部位 (Body Part) | 
| :--- | :--- |
| **D1** | 左前腳 - 髖關節/大腿 (Front Left Hip) |
| **D2** | 左前腳 - 膝關節/小腿 (Front Left Knee) |
| **D3** | 右前腳 - 髖關節/大腿 (Front Right Hip) |
| **D4** | 右前腳 - 膝關節/小腿 (Front Right Knee) |
| **D5** | 左後腳 - 髖關節/大腿 (Back Left Hip) |
| **D6** | 左後腳 - 膝關節/小腿 (Back Left Knee) |
| **D7** | 右後腳 - 髖關節/大腿 (Back Right Hip) |
| **D8** | 右後腳 - 膝關節/小腿 (Back Right Knee) |

> ⚠️ **小提醒 (Important Note):** 
> 8 顆馬達需要很大的力氣！請務必另外接上 5V 的電池或電源給馬達，**不要**只靠開發板供電，不然機器狗會因為沒吃飽而當機發抖喔！
> 8 servos require a lot of power! Please use an external 5V battery/power supply for the servos. Do not power them directly from the development board, or the robot dog will crash from being too hungry!

---

## 🎮 怎麼玩？ / How to Play?

1. **開機 (Power On)**：
   插上電源，讓機器狗醒來。 
   (Plug in the power to wake up the dog.)

2. **連線 (Connect)**：
   用手機或電腦打開 Wi-Fi，連接到你家裡的 Wi-Fi 路由器（程式預設是 `Xiaomi_4C69`，密碼 `88888888`，你可以自己在程式碼中改成你家的 Wi-Fi）。
   (Connect your phone to your Wi-Fi network.)

3. **開啟遙控器 (Open Controller)**：
   在瀏覽器（例如 Chrome 或 Safari）的網址列輸入機器狗的專屬 IP 位址（可以從 Arduino IDE 的序列埠監控視窗看到）。
   (Open your browser and type the dog's IP address.)

4. **開始控制！(Start Playing!)**：
   - ⬆️ **前進 (Forward)**：狗狗往前爬行
   - ⬇️ **後退 (Backward)**：狗狗往後倒退
   - 🔄 **左轉/右轉 (Left/Right)**：讓狗狗轉彎
   - 👋 **揮手 (Wave)**：讓狗狗對你打招呼！
   - 🐸 **威嚇 (Intimidate)**：狗狗會做出深蹲起立的動作
   - ⏸️ **暫停 (Pause)**：讓狗狗停下來休息 (馬達會放鬆軟掉，方便你用手轉動關節)
   - 🦶 **單步除錯 (Step)**：工程師專用！讓狗狗一格一格像定格動畫一樣動作。

快點拿起手機，跟你的機器狗一起玩吧！🐕
Grab your phone and start playing with your robot dog! 🐕
