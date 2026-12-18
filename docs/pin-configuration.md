# Pin Configuration

This document describes the pin assignments of the Smart Trash Bin system using Arduino Uno.

## 1. Ultrasonic Sensor 1 (Object Detection)

The first HC-SR04 sensor detects objects near the trash bin to trigger automatic lid opening.

| HC-SR04 Pin | Arduino Uno Pin |
|---|---|
| TRIG | D11 |
| ECHO | D12 |
| VCC | 5V |
| GND | GND |

## 2. Ultrasonic Sensor 2 (Fill-Level Monitoring)

The second HC-SR04 sensor measures the distance between the sensor and the waste surface to estimate the trash bin's fill level.

| HC-SR04 Pin | Arduino Uno Pin |
|---|---|
| TRIG | D9 |
| ECHO | D10 |
| VCC | 5V |
| GND | GND |

## 3. Servo Motor (SG90)

The servo controls the automatic opening and closing mechanism of the trash bin lid.

| Servo Wire | Connection |
|---|---|
| Signal | Arduino Uno D6 |
| VCC | ESP32 DevKit 5V |
| GND | Common GND |

## 4. LCD I2C 16x2

The LCD displays the system status, fill percentage, and opening count.

| LCD Pin | Arduino Uno Pin |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | 5V |
| GND | GND |

## 5. LED Indicators

| Component | Arduino Uno Pin |
|---|---|
| Green LED | D7 |
| Red LED | D8 |

## 6. Buzzer

| Buzzer Pin | Arduino Uno Pin |
|---|---|
| Signal (+) | D5 |
| GND (-) | GND |

## 7. Notes

- Arduino Uno acts as the main controller.
- ESP32 DevKit provides an additional 5V supply for the servo motor.
- Arduino Uno, ESP32 DevKit, servo, and LED circuit share a common ground.
- Ensure that the power supply can provide sufficient current for the servo motor.
