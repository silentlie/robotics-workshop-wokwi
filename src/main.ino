#include <Arduino.h>

const int potPin = 34;
int rawValue = 0;
float voltage = 0.0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  rawValue = analogRead(potPin);
  voltage = rawValue * (3.3 / 4095.0);
  Serial.print("Raw Value: ");
  Serial.print(rawValue);
  Serial.print(" | Voltage: ");
  Serial.println(voltage);
  delay(200);
}
