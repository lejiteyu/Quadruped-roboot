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

## 💻 怎麼把大腦裝進去？ / How to Install the Brain?

> [!WARNING]
> **這支程式是為 ESP8266 開發板（例如 NodeMCU）專屬量身打造的！** 
> 程式內部使用了 ESP8266 專用的 Wi-Fi 函式庫，如果你使用 ESP32 或是 Arduino UNO 等其他板子來編譯，會導致嚴重的程式錯誤 (Compilation Error) 喔！
> **This program is strictly designed for ESP8266 boards (like NodeMCU)!** 
> It uses ESP8266-specific Wi-Fi libraries. Using an ESP32 or other boards will result in compilation errors!
要讓機器狗動起來，你需要把程式碼（大腦）上傳到它的晶片裡：
To make the robot dog move, you need to upload the code (the brain) into its chip:

1. **下載程式 (Download the Code)**：
   打開這個專案裡的 `Servo_Test` 資料夾。
   Open the `Servo_Test` folder in this project.
2. **打開大腦 (Open the Brain)**：
   用 Arduino IDE 軟體打開裡面的 `Servo_Test.ino` 檔案。
   Use Arduino IDE software to open the `Servo_Test.ino` file inside.
3. **選擇板子 (Select Board)**：
   在 Arduino IDE 裡面，板子 (Board) 請選擇 **NodeMCU 1.0 (ESP-12E Module)** (或其他相容的 ESP8266 板子)。
   In Arduino IDE, select **NodeMCU 1.0 (ESP-12E Module)** as your board.
4. **上傳 (Upload)**：
   用 USB 線把 NodeMCU 連接到電腦，然後點擊「上傳 (Upload)」。上傳成功後，機器狗的大腦就安裝完畢囉！
   Connect the NodeMCU to your computer with a USB cable, then click "Upload". Once successful, the robot dog's brain is ready!

---

## 🔧 初次啟動與校正 / First Time Setup & Calibration

> [!IMPORTANT]
> **很重要！鎖上螺絲前必看！ (Read before screwing the legs!)**

當程式第一次上傳成功、且機器狗剛過電開機時，程式會自動將 8 顆 SG90 馬達全部**「歸零 (轉到 90 度中心點)」**。
When the program starts, it automatically moves all 8 servos to their **center position (90 degrees)**.

1. **先不要鎖腳 (Don't attach legs yet)**：請在還沒裝上大腿和小腿零件的情況下開機。
2. **等待歸零 (Wait for centering)**：聽到馬達「嘰」一聲轉動後停下，代表它們已經到達 90 度。
3. **裝上零件 (Attach the legs)**：此時，請將機器狗的 4 隻腳以**「完美直立的站姿 (垂直於地面)」**對準齒輪套上去，然後再鎖上螺絲。
4. **如果歪掉 (If it looks crooked)**：如果開機後發現它的腳是歪的、無法好好站立，代表您當初鎖螺絲的角度不對。請把螺絲拔掉，把腳拔出來，在開機狀態下重新以「立正站好」的姿勢插回去鎖緊！
*(If the dog doesn't stand perfectly straight after powering on, it means the legs were screwed on at the wrong angle. Remove the screws, take off the legs, and reattach them in a perfect standing posture while the robot is powered on!)*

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
