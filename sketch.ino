// Smart Dustbin with Servo (Arduino Uno + HC-SR04 + servo)
// The lid opens when a hand comes near and closes after it moves away.

#include <Servo.h>

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int SERVO_PIN = 6;

const int OPEN_DISTANCE = 30;   // cm
const int CLOSED_ANGLE = 0;
const int OPEN_ANGLE = 90;
const unsigned long HOLD_TIME = 3000;  // lid stays open this long (ms)

Servo lid;
bool isOpen = false;
unsigned long lastSeen = 0;     // last time a hand was detected

// Returns the distance in cm, or -1 if no echo comes back
long readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.0343 / 2;
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  lid.attach(SERVO_PIN);
  lid.write(CLOSED_ANGLE);
  Serial.begin(9600);
  Serial.println("Dustbin ready - lid closed");
}

void loop() {
  long distance = readDistance();

  if (distance >= 0 && distance <= OPEN_DISTANCE) {
    lastSeen = millis();
    if (!isOpen) {
      lid.write(OPEN_ANGLE);
      isOpen = true;
      Serial.println("Hand detected - lid opened");
    }
  } else if (isOpen && millis() - lastSeen >= HOLD_TIME) {
    lid.write(CLOSED_ANGLE);
    isOpen = false;
    Serial.println("Lid closed");
  }
  delay(200);
}
