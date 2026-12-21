
# Gesture-Controlled Wireless Air Mouse Using ESP32-C3

A wireless air mouse that allows users to control a computer cursor through hand gestures using an ESP32-C3, MPU6050 motion sensor, and TTP223 touch sensor.

## Features
- Wireless Bluetooth Low Energy (BLE) mouse control
- Motion-based cursor movement using MPU6050
- Touch-based left and right click
- Long-press middle click
- Compact ESP32-C3 Super Mini design

## Hardware Components
- ESP32-C3 Super Mini
- MPU6050 Gyroscope and Accelerometer
- TTP223 Capacitive Touch Sensor
- Battery
- Battery driver
- Slide switch

## Circuit Connections

| Component | ESP32-C3 |
|---|---|
| MPU6050 SDA | GPIO 4 |
| MPU6050 SCL | GPIO 3 |
| MPU6050 VCC | 3.3V |
| MPU6050 GND | GND |
| MPU6050 AD0 | GND |
| TTP223 OUT | GPIO 2 |
| TTP223 VCC | 3.3V |
| TTP223 GND | GND |

## Working Principle
The MPU6050 detects hand movement and sends motion data to the ESP32-C3. The ESP32-C3 processes the sensor readings and translates them into cursor movements. The TTP223 touch sensor provides mouse-click functionality. The device communicates with a computer over BLE.

## Software
- Arduino IDE
- ESP32 board package
- MPU6050 library
- HijelHID BLE Mouse library

## Project Status
Working prototype. BLE pairing and cursor movement tested successfully.

## Future Improvements
- Improved motion calibration
- Adjustable cursor sensitivity
- Rechargeable battery integration
- Compact enclosure design

### Block Diagram
![Block Diagram](Block_Diagram/block_diagram.png)

### Circuit Diagram
![Circuit Diagram](Circuit_Diagram/circuit_diagram.png)

## Author
Piyush Bhardwaj
B.Tech Electronics and Communication Engineering Project
