# 3D-Printed Shoulder Rotator Cuff Prototype

**Course:** BME463 Biomechatronic Systems

## Overview
This project is a biomechatronic benchtop prototype of the human shoulder rotator cuff mechanism, built using 3D-printed parts (scapula top/bottom, humerus head, and humerus shaft), threads/elastic fishing lines, and an Arduino Uno control system[cite: 15, 18]. The model uses two MG90S servo motors controlled via an XY joystick to drive simplified shoulder movements, while an MPU6050 IMU sensor mounted on the humerus measures the real-time tilt angle and displays live telemetry on both an SSD1306 OLED screen and the Serial Monitor[cite: 18].

## Features
- **Dual-Axis Servo Control:**
  - **Y-Axis Servo (Half Horn):** Controls elevation from `0°` to `180°` as the joystick is pushed forward (humerus lifts to its mechanical limit on the 3D-printed rig)[cite: 18].
  - **X-Axis Servo (Full Horn):** Centered at `90°`, rotating left and right (`0°`–`180°`) proportionally with joystick deflection[cite: 18].
- **Real-Time Angle Sensing:** Uses an MPU6050 accelerometer over I2C to calculate humerus tilt angle using `atan2`[cite: 18].
- **Startup Calibration:** Runs a 1-second calibration routine at startup while the humerus is held steady, saving the initial angle as `shoulderZeroOffset` so subsequent readings are relative to the starting position[cite: 18].
- **Live Telemetry:** Displays the shoulder angle and servo positions (`SY`, `SX`) simultaneously on a 128x64 SSD1306 I2C OLED screen and the Arduino Serial Monitor (`115200` baud)[cite: 18].
- **Deadzone Filtering:** Applies a deadzone (`±25` around `512`) to prevent joystick jitter near the neutral center position[cite: 18].

## Hardware Components
- Arduino Uno
- 2x Tower Pro MG90S Micro Servo Motors (one with a half horn, one with a full horn)
- XY Joystick Module
- MPU6050 6-DOF IMU Sensor Module
- SSD1306 128x64 I2C OLED Display
- Mini Breadboard & Jumper Wires
- 3D-Printed Rotator Cuff Parts (Scapula bottom & top, Humerus head & shaft)
- Threads and elastic fishing lines (for actuation and joint stabilization)[cite: 18]

## Wiring & Pinout
All components are powered directly from the Arduino Uno `5V` pin and share a common `GND` rail on the breadboard[cite: 18].

| Component | Module Pin | Arduino Uno Pin | Notes |
| :--- | :--- | :--- | :--- |
| **XY Joystick** | `VCC` | `5V` | Power |
| | `GND` | `GND` | Common ground |
| | `VRx` | `A0` | X-axis (Full-horn servo) |
| | `VRy` | `A1` | Y-axis (Half-horn servo) |
| **Servo Y (Half Horn)** | `SIG` (Orange/Yellow) | `D9` | PWM control (Elevation) |
| | `VCC` (Red) | `5V` | Power |
| | `GND` (Brown/Black) | `GND` | Common ground |
| **Servo X (Full Horn)** | `SIG` (Orange/Yellow) | `D10` | PWM control (Rotation) |
| | `VCC` (Red) | `5V` | Power |
| | `GND` (Brown/Black) | `GND` | Common ground |
| **MPU6050 IMU** | `VCC` | `5V` | Power |
| | `GND` | `GND` | Common ground |
| | `SDA` | `A4` | Shared I2C Data (`0x68`) |
| | `SCL` | `A5` | Shared I2C Clock |
| **SSD1306 OLED** | `VCC` | `5V` | Power |
| | `GND` | `GND` | Common ground |
| | `SDA` | `A4` | Shared I2C Data (`0x3C`) |
| | `SCL` | `A5` | Shared I2C Clock |[cite: 18]

## Software & Libraries
Developed using the **Arduino IDE**. The following libraries are required:
- `Servo.h` (Built-in)
- `Wire.h` (Built-in)
- `Adafruit_GFX.h` (Install via Arduino Library Manager)
- `Adafruit_SSD1306.h` (Install via Arduino Library Manager)[cite: 18]

## How to Use
1. Assemble the 3D-printed scapula and humerus parts using threads/elastic lines and mount the MPU6050 sensor onto the humerus shaft.
2. Connect the electronics according to the wiring table above.
3. Open the `.ino` file in the Arduino IDE, install `Adafruit GFX` and `Adafruit SSD1306`, select **Arduino Uno**, and upload the code.
4. Keep the humerus steady in its initial resting position during the **1-second startup calibration** (`1sn Kalibrasyon...` on the OLED).
5. Move the joystick to control the shoulder prototype and monitor the angle readings on the OLED display or Serial Monitor at **115200 baud**[cite: 18].

## Notes
- If the OLED display does not initialize, verify the I2C address (`0x3C` or `0x3D`) and check the `A4`/`A5` connections[cite: 18].
- Due to mechanical limits of the 3D-printed joint and linkages, the humerus stops at its maximum physical lifting angle even when the servo command reaches `180°`.
