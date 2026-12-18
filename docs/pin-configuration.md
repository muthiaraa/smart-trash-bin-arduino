# Pin Configuration

This document describes the pin assignments of the Smart Trash Bin system using Arduino Uno.

## 1. Ultrasonic Sensor (Object Detection)

The HC-SR04 sensor detects objects near the trash bin to trigger automatic lid opening.

| **HC-SR04 Pin** | **Arduino Uno Pin** |
| --------------- | ------------------- |
| TRIG            | D11                 |
| ECHO            | D12                 |
| VCC             | 5V                  |
| GND             | GND                 |

## 2. Servo Motor (SG90)

The servo controls the automatic opening and closing mechanism of the trash bin lid.

| **Servo Wire** | **Connection**  |
| -------------- | --------------- |
| Signal         | Arduino Uno D6  |
| VCC            | ESP32 DevKit 5V |
| GND            | Common GND      |

## 3. LCD I2C 16x2

The LCD displays the system status and opening count.

| **LCD Pin** | **Arduino Uno Pin** |
| ----------- | ------------------- |
| SDA         | A4                  |
| SCL         | A5                  |
| VCC         | 5V                  |
| GND         | GND                 |

I2C Address: `0x27`

## 4. LED Indicators

| **Component** | **Arduino Uno Pin** |
| ------------- | ------------------- |
| Green LED     | D7                  |
| Red LED       | D8                  |

## 5. Buzzer

| **Buzzer Pin** | **Arduino Uno Pin** |
| -------------- | ------------------- |
| Signal (+)     | D5                  |
| GND (-)        | GND                 |

## 6. Notes

- Arduino Uno acts as the main controller of the system.
- ESP32 DevKit provides a 5V power supply for the SG90 servo motor through its USB power input.
- Arduino Uno, ESP32 DevKit, HC-SR04 sensor, servo, LCD, buzzer, and LED circuit share a common ground.
- Ensure that the 5V power supply can provide sufficient current for the servo motor.
