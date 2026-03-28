#include <Arduino.h>

const int dirPin = 14;
const int stepPin = 12;

void setup()
{
    pinMode(dirPin, OUTPUT);
    pinMode(stepPin, OUTPUT);
}

void loop()
{
    digitalWrite(dirPin, HIGH);
    Serial.println("Direction: Clockwise");
    for (int i = 0; i < 200; i++)
    {
        digitalWrite(stepPin, HIGH);
        delayMicroseconds(2000);
        digitalWrite(stepPin, LOW);
        delayMicroseconds(2000);
    }
    delay(1000);

    digitalWrite(dirPin, LOW);
    Serial.println("Direction: Counterclockwise");
    for (int i = 0; i < 200; i++)
    {
        digitalWrite(stepPin, HIGH);
        delayMicroseconds(2000);
        digitalWrite(stepPin, LOW);
        delayMicroseconds(2000);
    }
    delay(1000);
}
