# Smart Trash Bin 🗑️

An Arduino Uno-based automatic trash bin system with object detection and waste capacity monitoring.

## 📌 Project Overview

Smart Trash Bin is an automatic trash bin prototype designed to reduce direct physical contact when disposing of waste.

The system uses two HC-SR04 ultrasonic sensors. The first sensor detects nearby objects to trigger automatic lid opening, while the second sensor monitors the trash bin's fill level.

The system integrates an Arduino Uno, servo motor, LCD, LEDs, and buzzer.

## 🎯 Project Objectives

- Develop an automatic trash bin mechanism.
- Detect nearby objects using ultrasonic sensors.
- Automatically open and close the trash bin lid.
- Monitor waste capacity.
- Display system information through an LCD.
- Provide visual and audio status indicators.

## 🛠️ Hardware Components

| Component | Function |
|---|---|
| Arduino Uno | Main microcontroller |
| ESP32 DevKit | Additional 5V power source for servo |
| HC-SR04 (2 units) | Object detection and fill-level monitoring |
| SG90 Servo Motor | Automatic lid mechanism |
| LCD I2C 16x2 | System information display |
| Green LED | Ready status indicator |
| Red LED | Full/error indicator |
| Buzzer | Audio notification |

## 🔌 Pin Configuration

| Component | Arduino Pin |
|---|---|
| HC-SR04 Outer TRIG | D11 |
| HC-SR04 Outer ECHO | D12 |
| HC-SR04 Inner TRIG | D9 |
| HC-SR04 Inner ECHO | D10 |
| SG90 Servo Signal | D6 |
| Green LED | D7 |
| Red LED | D8 |
| Buzzer | D5 |
| LCD SDA | A4 |
| LCD SCL | A5 |

## ⚙️ System Parameters

| Parameter | Value |
|---|---|
| Object detection range | 2–8 cm |
| Detection validation | 2 consecutive readings |
| Bin reference height | 14.5 cm |
| Full threshold | Remaining space ≤ 5 cm |
| Median filter | 3 readings |
| Lid open duration | 5 seconds |
| LCD standby duration | 15 seconds |
| Servo closed position | 0° |
| Servo open position | 180° |

## 🧠 System Architecture

- **Input:** Two HC-SR04 ultrasonic sensors.
- **Processing:** Arduino Uno performs distance filtering, object validation, fill-level calculation, and control logic.
- **Output:** Servo motor, LCD, LEDs, and buzzer.

## 🔄 System Workflow

1. Initialize all components.
2. Read object distance using the outer HC-SR04.
3. Read waste level using the inner HC-SR04.
4. Process sensor readings using a median filter.
5. Validate object detection and calculate fill percentage.
6. Open the lid if an object is detected and the bin is not full.
7. Keep the lid open for 5 seconds.
8. Close the lid and resume sensor monitoring.

## 🔋 Power Supply

The ESP32 DevKit provides a 5V connection for the SG90 servo motor. The servo control signal is connected to Arduino Uno pin D6.

The Arduino Uno, ESP32 DevKit, servo, and LED circuit share a common ground. Since the ESP32 DevKit is powered through USB, servo power stability depends on the available current.

## 📸 Project Documentation

### Prototype

**Lid Closed**

![Smart Trash Bin - Lid Closed](images/prototype/lid-closed.jpeg)

**Lid Open**

![Smart Trash Bin - Lid Open](images/prototype/lid-open.jpeg)

## 🧪 Testing and Evaluation

Testing includes:
- Object detection within and outside the detection range.
- Two-consecutive-reading validation.
- Automatic lid opening and closing.
- Lid open duration.
- Waste fill-level detection.
- Full-bin and sensor-error indicators.
- LCD standby functionality.

Detailed testing procedures and actual test results are documented in [Testing Results](docs/testing-results.md).

## ⚠️ Limitations

- Sensor readings and servo operations still use blocking delays.
- Fill-level accuracy depends on sensor placement and waste surface conditions.
- Servo power stability requires attention.

## 🚀 Future Development

- Improve sensor measurement reliability.
- Improve servo power distribution.
- Optimize software responsiveness.
- Develop IoT-based waste monitoring.

## 👥 Contributors

- Muthiara Maharani Safvitri
- Sheila Sasa Kirani

## 📚 Course Information

Final Project – Mikroprosesor dan Mikrokontroler

## 📄 License

Academic project. License to be determined.
