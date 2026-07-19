#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include "Matrix_buttons.h" 

// ================= OLED 显示屏配置 (SH1106) =================
#define i2c_Address 0x3c 
#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
#define OLED_RESET -1   

Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ================= 引脚定义 =================
const int dirPin   = 8;
const int stepPin  = 9;
const int enPin    = 7;
const uint8_t keypadPin = A0;
const int relay1Pin = 10; 
const int relay2Pin = 11;

Matrix_buttons keypad;

// ================= 系统状态 =================
bool isLocked     = true;    
int  motorState   = 0;       // 0=停止, 1=前进, -1=后退
bool acPowerState = false;   // 220V 电机

// ================= 时间控制 =================
const unsigned long STEP_DELAY    = 500;   // 步进脉冲间隔 (us)
const unsigned long KEY_INTERVAL  = 50;    // 键盘轮询间隔 (ms)
const unsigned long DEBOUNCE_TIME = 300;   // 按键去抖时间 (ms)，替代 delay(200)

unsigned long lastKeyReadTime = 0;
unsigned long lastStepTime    = 0;
unsigned long lastKey1Time    = 0;  // 用于 "1" 键去抖

// ================= 前向声明 =================
void updateOLEDDisplay();

// =================================================
void setup() {
  pinMode(stepPin,   OUTPUT);
  pinMode(dirPin,    OUTPUT);
  pinMode(enPin,     OUTPUT);
  pinMode(relay1Pin, OUTPUT);
  pinMode(relay2Pin, OUTPUT);
  
  digitalWrite(enPin,     LOW);
  digitalWrite(relay1Pin, LOW);
  digitalWrite(relay2Pin, LOW);

  Serial.begin(9600);

  if (!display.begin(i2c_Address, true)) { 
    Serial.println(F("SH1106 OLED 初始化失败"));
    for (;;); 
  }
  
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE); 
  updateOLEDDisplay(); 
}

// =================================================
void loop() {

  // ---------- 1. 键盘轮询（每 50ms 一次）----------
  if (millis() - lastKeyReadTime >= KEY_INTERVAL) {
    lastKeyReadTime = millis(); // ✅ 必须在 if 块内部最前面更新！

    String key = keypad.get_follow_sensor(keypadPin);
    bool stateChanged = false; 
    
    if (key != "NULL" && key != "") {

      // ==== D 键：全局锁定 / 解锁 ====
      if (key == "D") {
        isLocked = !isLocked; 
        if (isLocked) {
          motorState   = 0; 
          acPowerState = false;
          digitalWrite(relay1Pin, LOW);  // 先断继电器
          digitalWrite(relay2Pin, LOW);  // 再更新状态，顺序更安全
        }
        stateChanged = true;
      }
      
      // ==== 解锁状态下的控制 ====
      if (!isLocked) {

        // --- 步进电机 ---
        if (key == "2" && motorState != 1) {
          digitalWrite(dirPin, HIGH); 
          motorState = 1;             
          stateChanged = true;
        } 
        else if (key == "8" && motorState != -1) {
          digitalWrite(dirPin, LOW);  
          motorState = -1;            
          stateChanged = true;
        } 
        else if (key == "5" && motorState != 0) {
          motorState = 0;             
          stateChanged = true;
        }

        // --- 220V 继电器（非阻塞去抖，替代 delay(200)）---
        else if (key == "1") {
          if (millis() - lastKey1Time >= DEBOUNCE_TIME) { // ✅ 不再用 delay()
            lastKey1Time = millis();
            acPowerState = !acPowerState;
            digitalWrite(relay1Pin, acPowerState ? HIGH : LOW);
            digitalWrite(relay2Pin, acPowerState ? HIGH : LOW);
            stateChanged = true;
          }
        }
      }
    }
    
    if (stateChanged) {
      updateOLEDDisplay();
    }
  } // ---------- 键盘轮询结束 ----------

  // ---------- 2. 步进脉冲（非阻塞）----------
  if (motorState != 0 && !isLocked) {
    unsigned long currentMicros = micros();
    if (currentMicros - lastStepTime >= STEP_DELAY) {
      digitalWrite(stepPin, !digitalRead(stepPin));
      lastStepTime = currentMicros;
    }
  }
}

// ================= OLED 刷新 =================
void updateOLEDDisplay() {
  display.clearDisplay();
  
  // 顶部状态栏
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(isLocked ? "System: [LOCKED]" : "System: [UNLOCKED]");
  display.drawLine(0, 12, 128, 12, SH110X_WHITE); 

  if (isLocked) {
    display.setTextSize(1);
    display.setCursor(15, 30);
    display.print("Press 'D' to unlock");
  } else {
    // 步进电机状态（大字）
    display.setTextSize(2);
    display.setCursor(0, 18);
    if      (motorState ==  1) display.print(" FORWARD ");
    else if (motorState == -1) display.print(" BACKWARD");
    else                       display.print(" STOPPED ");

    // 220V 电机状态
    display.setTextSize(1);
    display.setCursor(0, 40);
    display.print("220V Motor: ");
    display.print(acPowerState ? "[ ON ]" : "[ OFF ]");
    
    // 底部提示
    display.setCursor(0, 55);
    display.print("1:AC  2/5/8:Step  D:Lock");
  }
  
  display.display(); 
}