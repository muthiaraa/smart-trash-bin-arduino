# Power Distribution

This document describes the power supply configuration of the Smart Trash Bin prototype.

## 1. Power Sources

- Arduino Uno is powered through its USB connection.
- ESP32 DevKit is powered through its USB connection.
- The ESP32 DevKit 5V pin provides a 5V connection for the SG90 servo motor.
- The Arduino Uno, ESP32 DevKit, and servo share a common ground (GND).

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
- ESP32 DevKit 5V pin supplies additional 5V power to the servo through its USB power input.
- The servo supply must provide sufficient current.
- All connected devices must share a common ground for reliable signal communication.
