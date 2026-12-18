# Testing Results

This document describes the testing scenarios and evaluation of the Smart Trash Bin prototype.

## 1. Testing Objectives

Testing is conducted to evaluate object detection, automatic lid operation, and the supporting output components.

## 2. Object Detection Testing

The object detection test evaluates the ultrasonic sensor's ability to detect objects within the configured distance range.

### Test Scenarios

| No. | Scenario | Expected Result |
|---|---|---|
| 1 | Object placed within the 2–8 cm detection range | The lid opens |
| 2 | Object placed beyond 8 cm | The lid remains closed |
| 3 | Two consecutive valid readings within the detection range | The system validates the object and triggers lid opening |
| 4 | Measurement of lid opening duration | The lid remains open for approximately 5 seconds |

### Observation Results

| Test | Actual Distance / Duration | Observation |
|---|---|---|
| Object within detection range | To be recorded | To be recorded |
| Object beyond detection range | To be recorded | To be recorded |
| Two consecutive valid readings | To be recorded | To be recorded |
| Lid opening duration | To be recorded | To be recorded |

Actual distance and duration measurements must be recorded based on physical observations.

## 3. Lid Mechanism Testing

This test evaluates the automatic lid mechanism and supporting output components.

### Test Procedure

1. Turn on the system and ensure the lid is closed.
2. Place an object within the 2–8 cm detection range.
3. Observe the servo opening movement and the 7 cm connecting stick.
4. Allow the lid to remain open for approximately 5 seconds.
5. Observe the automatic closing movement.
6. Test an object outside the detection range.
7. Observe the LCD, LED indicators, and buzzer during system operation.

### Expected Results

| Component / Function | Expected Result |
|---|---|
| Servo opening mechanism | Opens the lid when a valid object is detected |
| Servo closing mechanism | Returns the lid to the closed position automatically |
| LCD | Displays system information and status |
| LED indicators | Show system conditions |
| Buzzer | Provides audio notifications according to system conditions |

## 4. Supporting Component Evaluation

The LCD, LED indicators, and buzzer have been confirmed to function during the prototype evaluation.

Detailed observations can be recorded below.

| Component | Observation |
|---|---|
| LCD | Function confirmed |
| LED indicators | Function confirmed |
| Buzzer | Function confirmed |

## 5. Testing Conclusion

The prototype is evaluated based on object detection, lid mechanism operation, and supporting component functionality.

Actual distance measurements and lid opening duration should be documented using observed test data rather than estimated values.
