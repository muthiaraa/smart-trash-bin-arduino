# System Architecture

This document describes the architecture of the Smart Trash Bin prototype.

## 1. System Overview

Smart Trash Bin is an automatic waste bin prototype designed to reduce direct physical contact during waste disposal.

The system uses Arduino Uno with the ATmega328P microcontroller as its main controller. Two HC-SR04 ultrasonic sensors provide input data for object detection and waste fill-level monitoring.

The Arduino processes sensor readings and controls the output components according to the system conditions.

## 2. Input-Process-Output Architecture

### 2.1 Input

The system uses two HC-SR04 ultrasonic sensors:

| Sensor | Function | Arduino Pins |
|---|---|---|
| Outer HC-SR04 | Detects objects or hands near the bin | TRIG D11, ECHO D12 |
| Inner HC-SR04 | Measures remaining space inside the bin | TRIG D9, ECHO D10 |

### 2.2 Process

Arduino Uno ATmega328P performs the following operations:

- Reads distance measurements from both ultrasonic sensors.
- Applies a median filter using three measurements.
- Validates object detection using two consecutive readings within the configured range.
- Calculates the waste fill percentage.
- Checks full-bin and sensor-error conditions.
- Controls the servo, LCD, LEDs, and buzzer based on the detected conditions.

The HC2 sensor error condition is determined by a failure counter that reaches 10. However, certain zero-distance readings may reuse the last valid measurement instead of immediately increasing the error counter.

The program uses conditional control logic to manage system operation. It also uses `millis()` for LCD standby and LED blinking intervals, while some operations use blocking delays.

### 2.3 Output

| Component | Function |
|---|---|
| SG90 Servo Motor | Opens and closes the bin lid |
| LCD I2C 16x2 | Displays system status, fill percentage, and opening count |
| Green LED | Indicates the ready condition |
| Red LED | Indicates full-bin or sensor-error conditions |
| Buzzer | Provides audio notifications |

## 3. Hardware Mechanism

The SG90 servo motor acts as the lid actuator. A 7 cm connecting stick is attached to the servo arm to transfer movement to the bin lid.

The servo positions are configured as follows:

- 0°: Lid closed.
- 180°: Lid open.

## 4. System Configuration

| Parameter | Value |
|---|---|
| Object Detection Range | 2–8 cm |
| Required Consecutive Readings | 2 readings |
| Bin Reference Height | 14.5 cm |
| Full Threshold | 5 cm remaining space |
| Lid Open Duration | 5 seconds |
| LCD Standby Duration | 15 seconds |
| HC2 Error Threshold | 10 failed readings |

## 5. System Operating Conditions

The system operates under three main conditions:

- **Ready:** The bin is not full and no sensor error is detected.
- **Full:** The remaining space reaches the configured full threshold.
- **Sensor Error:** The inner sensor reaches the configured failure counter threshold.

When a valid object is detected and the bin is not full, the servo opens the lid automatically.

When the bin is full, the lid remains closed even if an object is detected. This behavior is controlled by the `bukaSaatPenuh` configuration, which is set to `false`.

## 6. Microcontroller Implementation

| Feature | Implementation |
|---|---|
| GPIO Digital I/O | Sensor inputs and output indicators |
| Timer | `millis()` for standby and blinking intervals |
| PWM / Servo | Servo position control through the Servo library |
| Sensor Processing | Median filtering and distance validation |
| UART | Serial Monitor output at 9600 baud |
| I2C | Communication with the LCD |
| Buzzer Control | `tone()` and `noTone()` for audio notifications |
| Control Logic | Conditional logic for system operating conditions |

## 7. System Limitations

- Sensor readings depend on sensor placement and waste surface conditions.
- Some operations use blocking delays.
- Servo power stability depends on the available 5V supply.
- The system does not include wireless or cloud-based monitoring.
