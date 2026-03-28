#include <Arduino.h>

const int ledPins[] = {13, 14, 26, 25};
void setup()
{
    Serial.begin(115200);
    for (int i = 0; i < 4; i++) {
        pinMode(ledPins[i], OUTPUT);
    }
}

void loop()
{
    for (int i = 0; i < 4; i++) {
        digitalWrite(ledPins[i], HIGH);
        delay(1000);
        digitalWrite(ledPins[i], LOW);
    }
    for (int i = 3; i >= 0; i--) {
        digitalWrite(ledPins[i], HIGH);
        delay(1000);
        digitalWrite(ledPins[i], LOW);
    }
}
