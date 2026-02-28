#include <Arduino.h>
#include <SoftwareSerial.h>

SoftwareSerial HC12(2, 3); // RX, TX

void setup() {
  HC12.begin(9600);   // default HC-12 baud rate
  pinMode(5, OUTPUT);
}

void loop() {
  digitalWrite(5, HIGH);
  delay(500);
  digitalWrite(5, LOW);
  HC12.println("NETSAP");
  delay(500);
}