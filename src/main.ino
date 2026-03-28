#include <Arduino.h>

const int potPin = 34;
const int ledPin = 12;

void setup()
{
    Serial.begin(9600);
    pinMode(potPin, INPUT);
    pinMode(ledPin, OUTPUT);
}

void loop()
{
    int rawValue = analogRead(potPin);
    float voltage = rawValue * (3.3 / 4095.0);
    Serial.print("Raw Value: ");
    Serial.print(rawValue);
    Serial.print(" | Voltage: ");
    Serial.print(voltage);
    Serial.print(" V | ");
    int brightness = map(rawValue, 0, 4095, 0, 255);
    Serial.print("Brightness: ");
    Serial.println(brightness);
    analogWrite(ledPin, brightness);
    delay(100);
}
