#include <Arduino.h>

const int pirPin = 34;

void setup()
{
    Serial.begin(9600);
    pinMode(pirPin, INPUT);
}

void loop()
{
    int motionState = digitalRead(pirPin);
    if (motionState == HIGH) {
        Serial.println("Motion detected!");
    } else {
        Serial.println("No motion.");
    }
    delay(500);
}
