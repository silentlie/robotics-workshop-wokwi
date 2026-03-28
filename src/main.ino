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
    int i = randomPin();
    digitalWrite(ledPins[i], HIGH);
    delay(randomTimer());
    digitalWrite(ledPins[i], LOW);
    delay(randomTimer());
}

int randomPin()
{
    return random(0, sizeof(ledPins));
}
int randomTimer()
{
    return random(50, 501);
}