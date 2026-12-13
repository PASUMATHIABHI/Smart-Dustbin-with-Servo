# Documentation

## Components
Arduino Uno, HC-SR04 ultrasonic sensor, servo motor.

## Wiring
| Part pin | Arduino pin |
|---|---|
| Sensor VCC / GND | 5V / GND |
| Sensor TRIG / ECHO | 9 / 10 |
| Servo V+ / GND | 5V / GND |
| Servo PWM | 6 |

## Working
When an object is within 30 cm, the servo turns to 90 degrees to open the lid.
The lid closes 3 seconds after the object was last detected.

## Note
A real build may need a separate 5V supply for the servo, with a common ground.
