#include <Wire.h>
#include <I2Cdev.h>
#include <MPU6050.h>
#include <HijelHID_BLEMouse.h>

#define SDA_PIN    4
#define SCL_PIN    3
#define TOUCH_PIN  2

MPU6050 mpu(0x68);

HijelBLEMouse mouse(
  "ESP32 Air Mouse",
  "My Air Mouse",
  100,
  3,
  false
);

// ================= MOVEMENT =================

float sensitivity = 800.0;
int deadZone = 3;

// ================= TOUCH =================

const unsigned long DOUBLE_TAP_TIME = 350;
const unsigned long LONG_PRESS_TIME = 600;

bool lastTouchState = LOW;

unsigned long touchStartTime = 0;
unsigned long lastReleaseTime = 0;

bool waitingForSecondTap = false;
bool longPressTriggered = false;

// =================================================
// SETUP
// =================================================

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("       ESP32 AIR MOUSE");
  Serial.println("================================");

  // I2C
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  // MPU6050
  Serial.println("Initializing MPU6050...");

  mpu.initialize();
  mpu.setSleepEnabled(false);

  delay(100);

  Serial.println("MPU6050 initialized at 0x68");

  // TTP223
  pinMode(TOUCH_PIN, INPUT);

  Serial.println("TTP223 ready.");

  // BLE
  Serial.println("Starting BLE Mouse...");

  mouse.begin();

  Serial.println("BLE Mouse started.");
  Serial.println("Device name: ESP32 Air Mouse");

  Serial.println();
  Serial.println("================================");
}

// =================================================
// LOOP
// =================================================

void loop() {

  // =================================================
  // MPU6050 → MOUSE
  // =================================================

  if (mouse.isPaired()) {

    int16_t ax, ay, az;
    int16_t gx, gy, gz;

    mpu.getMotion6(
      &ax,
      &ay,
      &az,
      &gx,
      &gy,
      &gz
    );

    // Repository-style mapping
    int dx = gy / sensitivity;
    int dy = -gx / sensitivity;

    // Dead zone
    if (abs(dx) < deadZone) {
      dx = 0;
    }

    if (abs(dy) < deadZone) {
      dy = 0;
    }

    // Smoothing
    static int avgDx = 0;
    static int avgDy = 0;

    avgDx = (avgDx * 4 + dx) / 5;
    avgDy = (avgDy * 4 + dy) / 5;

    // Send mouse movement
    if (avgDx != 0 || avgDy != 0) {
      mouse.move(avgDx, avgDy);
    }

    // Print values every 500 ms
    static unsigned long lastPrint = 0;

    if (millis() - lastPrint >= 500) {

      Serial.print("GX=");
      Serial.print(gx);

      Serial.print("  GY=");
      Serial.print(gy);

      Serial.print("  | dx=");
      Serial.print(dx);

      Serial.print("  dy=");
      Serial.println(dy);

      lastPrint = millis();
    }
  }

  // =================================================
  // TTP223 TOUCH
  // =================================================

  bool touchState = digitalRead(TOUCH_PIN);

  // Touch started
  if (touchState == HIGH &&
      lastTouchState == LOW) {

    touchStartTime = millis();
    longPressTriggered = false;
  }

  // Long press = middle click
  if (touchState == HIGH &&
      !longPressTriggered &&
      millis() - touchStartTime >= LONG_PRESS_TIME) {

    if (mouse.isPaired()) {
      mouse.click(MouseButton::Middle);
      Serial.println("MIDDLE CLICK");
    }

    longPressTriggered = true;
    waitingForSecondTap = false;
  }

  // Touch released
  if (touchState == LOW &&
      lastTouchState == HIGH) {

    unsigned long pressDuration =
      millis() - touchStartTime;

    if (!longPressTriggered &&
        pressDuration < LONG_PRESS_TIME) {

      // Double tap = right click
      if (waitingForSecondTap &&
          millis() - lastReleaseTime <= DOUBLE_TAP_TIME) {

        if (mouse.isPaired()) {
          mouse.click(MouseButton::Right);
          Serial.println("RIGHT CLICK");
        }

        waitingForSecondTap = false;
      }

      // First tap
      else {

        waitingForSecondTap = true;
        lastReleaseTime = millis();
      }
    }
  }

  // Single tap = left click
  if (waitingForSecondTap &&
      millis() - lastReleaseTime > DOUBLE_TAP_TIME) {

    if (mouse.isPaired()) {
      mouse.click(MouseButton::Left);
      Serial.println("LEFT CLICK");
    }

    waitingForSecondTap = false;
  }

  lastTouchState = touchState;

  delay(5);
}
