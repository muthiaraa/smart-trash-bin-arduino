# Pin Configuration

This document describes the pin assignments and wiring connections of the Smart Trash Bin prototype.

## 1. Main Controller

The Arduino Uno acts as the main controller. It processes sensor readings and controls the servo motor, LCD, LEDs, and buzzer.

The ESP32 DevKit is used to provide a 5V connection for the servo motor.

## 2. Ultrasonic Sensors (HC-SR04)

The system uses two HC-SR04 ultrasonic sensors with different functions.

### 2.1 Outer Sensor (Object Detection)

The outer sensor detects objects or hands near the trash bin to trigger automatic lid opening.

| HC-SR04 Pin | Arduino Uno Pin |
|---|---|
| TRIG | D11 |
| ECHO | D12 |
| VCC | 5V |
| GND | Common GND |

### 2.2 Inner Sensor (Fill-Level Monitoring)

The inner sensor measures the remaining space inside the trash bin to determine its fill level.

| HC-SR04 Pin | Arduino Uno Pin |
|---|---|
| TRIG | D9 |
| ECHO | D10 |
| VCC | 5V |
| GND | Common GND |

## 3. Servo Motor (SG90)

The servo motor controls the opening and closing mechanism of the lid.

| Servo Wire | Connection |
|---|---|
| Signal | Arduino Uno D6 |
| VCC (Red) | ESP32 DevKit 5V |
| GND (Brown/Black) | Common GND |

The servo is configured to use 0° for the closed position and 180° for the open position.

## 4. LCD I2C 16x2

The LCD displays system status, fill percentage, and the number of lid openings.

| LCD Pin | Arduino Uno Pin |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | 5V |
| GND | Common GND |

I2C Address: `0x27`

## 5. LED Indicators

| Component | Arduino Uno Pin |
|---|---|
| Green LED | D7 |
| Red LED | D8 |

The green LED indicates the ready state, while the red LED indicates a full-bin or sensor-error condition.

## 6. Buzzer

| Buzzer Pin | Arduino Uno Pin |
|---|---|
| Signal (+) | D5 |
| GND (-) | Common GND |

The buzzer provides audio notifications during system operation.

## 7. Wiring Notes

- Arduino Uno is the main controller.
- Both HC-SR04 sensors, the LCD, and the buzzer are connected to the Arduino Uno.
- The servo signal is controlled by Arduino Uno pin D6.
- The ESP32 DevKit 5V pin is used as the servo's 5V connection.
- Arduino Uno, ESP32 DevKit, both ultrasonic sensors, servo, LCD, buzzer, and LED circuit must share a common ground.
- Ensure that the servo power supply can provide sufficient current.
