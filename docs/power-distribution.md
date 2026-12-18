# Power Distribution

This document describes the power supply configuration of the Smart Trash Bin prototype.

## 1. Power Sources

- Arduino Uno receives power through its USB connection.
- ESP32 DevKit receives power through its USB connection.
- The ESP32 DevKit 5V pin supplies additional power to the SG90 servo motor.

## 2. Servo Power Connection

| Servo Wire | Connection |
|---|---|
| VCC (Red) | ESP32 DevKit 5V |
| GND (Brown/Black) | Common GND |
| Signal (Orange/Yellow) | Arduino Uno D6 |

## 3. Common Ground

The following components share a common ground:

- Arduino Uno GND
- ESP32 DevKit GND
- Servo GND
- LED circuit GND

## 4. Important Notes

- Arduino Uno remains the main controller.
- ESP32 DevKit is used as an additional 5V power source for the servo.
- The servo supply must provide sufficient current.
- All connected devices must share a common ground for reliable signal communication.
