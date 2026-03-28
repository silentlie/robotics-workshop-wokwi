#include <Arduino.h>

const int pirPin = 34;
const int ledPin = 25;

void setup()
{
    Serial.begin(9600);
    pinMode(pirPin, INPUT);
    pinMode(ledPin, OUTPUT);
}

void loop()
{
    int motionState = digitalRead(pirPin);
    if (motionState == HIGH) {
        Serial.println("Motion detected!");
        digitalWrite(ledPin, HIGH);
    } else {
        Serial.println("No motion.");
        digitalWrite(ledPin, LOW);
    }
    delay(500);
}
