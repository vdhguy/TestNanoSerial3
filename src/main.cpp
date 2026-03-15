#include <Arduino.h>
#include <SoftwareSerial.h>

SoftwareSerial HC12(2, 3); // RX, TX

#define TRIG_PIN 6
#define ECHO_PIN 7

// Returns distance in cm, or -1 on timeout
float measureDistance() {
  // Send 10 µs trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure echo pulse width (timeout after 30 ms → ~5 m)
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;

  return duration / 58.0;  // µs → cm  (speed of sound: 343 m/s)
}

void setup() {
  Serial.begin(9600);
  HC12.begin(9600);
  pinMode(5, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  digitalWrite(5, HIGH);
  delay(500);
  digitalWrite(5, LOW);
  float distance = measureDistance();
  if (distance < 0) {
    Serial.println("Distance: out of range");
    HC12.println("OOR");
  } else {
    Serial.print("Distance: ");
    Serial.print(distance, 1);
    Serial.println(" cm");
    HC12.println(distance, 1);
  }

  delay(500);
}