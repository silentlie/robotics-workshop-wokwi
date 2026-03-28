#include <Arduino.h>

const int led1Pin = 13;
const int led2Pin = 14;
void setup()
{
    Serial.begin(115200);
    pinMode(led1Pin, OUTPUT);
    pinMode(led2Pin, OUTPUT);
}

void loop()
{
    digitalWrite(led1Pin, HIGH);
    digitalWrite(led2Pin, LOW);
    delay(1000);
    digitalWrite(led1Pin, LOW);
    digitalWrite(led2Pin, HIGH);
    delay(1000);
}
