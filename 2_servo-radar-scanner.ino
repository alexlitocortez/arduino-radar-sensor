#include <Servo.h>

#include <Servo.h>

Servo servoMotor;

const int trigPin = 12;
const int echoPin = 13;

long duration;
int distance;

void setup() {
  Serial.begin(9600);
  servoMotor.attach(9);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  // Sweep from 0° to 180°
  for (int angle = 0; angle <= 180; angle++) {
    servoMotor.write(angle);
    delay(15);
    distance = getDistance();
    Serial.print("Angle: ");
    Serial.print(angle);
    Serial.print(" | Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  // Sweep back from 180° to 0°
  for (int angle = 180; angle >= 0; angle--) {
    servoMotor.write(angle);
    delay(15);
    distance = getDistance();
    Serial.print("Angle: ");
    Serial.print(angle);
    Serial.print(" | Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; // convert to cm
  return distance;
}