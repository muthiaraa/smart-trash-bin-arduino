  # System Workflow

This document explains the operating sequence of the Smart Trash Bin prototype.

## 1. System Initialization

When the system starts:

1. Arduino Uno initializes the input and output pins.
2. The servo is attached to pin D6 and moves to the closed position (0°).
3. The LCD initializes and displays the startup message.
4. The buzzer produces a short startup notification.
5. The system begins monitoring the ultrasonic sensors.

## 2. Sensor Reading

The system uses two HC-SR04 sensors:

- **Outer sensor (HC1):** Detects objects or hands near the bin.
- **Inner sensor (HC2):** Measures the remaining space inside the bin.

Each sensor reading uses three measurements. The median value is selected to reduce the effect of unstable readings.

A short delay is inserted between sensor measurements to reduce interference between ultrasonic signals.

## 3. Object Detection

The outer sensor uses a configured detection range of 2–8 cm.

The system requires two consecutive readings within this range before considering an object detected.

If the condition is satisfied, the controller checks the bin status.

## 4. Waste Fill-Level Monitoring

The inner sensor measures the distance between the sensor and the waste surface.

The fill percentage is calculated using:

`Fill Percentage = ((Bin Height - Measured Distance) / (Bin Height - Full Threshold)) × 100`

Configured parameters:

- Bin reference height: 14.5 cm.
- Full threshold: 5 cm remaining space.

The calculated percentage is limited to a range of 0–100%.

## 5. Lid Control Sequence

The lid operation follows four conceptual stages:

### IDLE

The system monitors the sensors and waits for two consecutive valid object readings within the 2–8 cm range.

### MEMBUKA

When an object is detected and the bin is not full, the servo is commanded to move to 180°.

The servo mechanism uses a 7 cm connecting stick to move the lid.

### TERBUKA

The lid remains open for approximately 5 seconds.

### MENUTUP

The servo is commanded to return to 0°. The program then waits approximately 800 ms before resuming normal monitoring.

The four stages describe the intended operating sequence. The current Arduino implementation manages them through conditional control logic rather than a separate explicit FSM state variable.

## 6. Status Indicators

### Ready Condition

- Green LED turns on.
- Red LED turns off.
- Buzzer is inactive.
- LCD displays the ready status and fill percentage.

### Full Condition

- Green LED turns off.
- Red LED blinks.
- Buzzer produces alternating tones.
- LCD displays the full-bin warning.

When the bin is full, the lid remains closed even if an object is detected because the `bukaSaatPenuh` configuration is set to `false`.

### Sensor Error Condition

- Green LED turns off.
- Red LED blinks.
- Buzzer is inactive.
- LCD displays the HC2 error message.

## 7. LCD Standby

The LCD backlight turns off after 15 seconds without relevant activity. Object detection, full-bin status, and sensor-error conditions can reset the activity timer.

Sensor monitoring continues while the LCD backlight is off. The backlight turns on again when the activity timer is reset.

## 8. Continuous Operation

After completing the lid operation, the system resumes sensor monitoring.

The system continuously checks object proximity, waste fill level, and sensor conditions while powered on. Some operations use blocking delays during sensor reading and lid movement.
