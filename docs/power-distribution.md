# Power Distribution

This document describes the power distribution and grounding configuration of the Smart Trash Bin prototype.

## 1. Power Sources

The prototype uses two USB-powered development boards:

- Arduino Uno is powered through its USB connection and acts as the main controller.
- ESP32 DevKit is powered through its USB connection. Its 5V pin provides a connection to the servo motor's power input.

The ESP32 DevKit is not used as the main controller.

## 2. Servo Power Connection

The SG90 servo motor receives its control signal from the Arduino Uno and its 5V connection from the ESP32 DevKit.

| Servo Wire | Connection |
|---|---|
| VCC (Red) | ESP32 DevKit 5V |
| GND (Brown/Black) | Common GND |
| Signal (Orange/Yellow) | Arduino Uno D6 |

The ESP32 DevKit 5V pin provides a path from its USB power input. It should not be considered an independent regulated power source.

If the servo causes voltage drops, unstable operation, or board resets, use a suitable external regulated 5V supply.

## 3. Common Ground Configuration

All system components must share a common ground reference.

The common ground includes:

- Arduino Uno GND
- ESP32 DevKit GND
- Outer HC-SR04 GND
- Inner HC-SR04 GND
- SG90 servo GND
- LCD I2C GND
- Buzzer GND
- LED circuit GND

A common ground is necessary to ensure reliable signal communication between the controller and connected components.

## 4. Power Distribution Notes

- Arduino Uno remains the main controller.
- ESP32 DevKit provides the 5V connection used by the servo.
- The servo requires sufficient current, especially during movement.
- An external regulated 5V supply may be needed if the existing power connection is insufficient.
- When using an external servo supply, connect its GND to the system's common ground.
- Check the power connections before operating the prototype.
