#include <Arduino.h>
#include <ESP32Servo.h>

Servo myServo;

const int potPin = 34;
const int servoPin = 23;

void setup()
{
    Serial.begin(115200);
    myServo.attach(servoPin);
    pinMode(potPin, INPUT);
}

void loop()
{
    int potValue = analogRead(potPin);
    int angle = map(potValue, 0, 4095, 0, 180);
    myServo.write(angle);
    Serial.print("Potentiometer Value: ");
    Serial.print(potValue);
    Serial.print(" -> Servo Angle: ");
    Serial.println(angle);
    delay(15);
}
