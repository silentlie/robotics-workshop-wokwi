#include <Arduino.h>

const int buttonPin = 14;

void setup() {
  Serial.begin(9600);
    pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
    int buttonState = digitalRead(buttonPin);
    if (buttonState == LOW) {
        Serial.println("Button Pressed");
        delay(200);
    }
}
