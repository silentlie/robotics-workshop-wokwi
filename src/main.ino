#include <Arduino.h>
#include <ESP32Servo.h>

Servo myServo;

const int servoPin = 23;

void setup()
{
    Serial.begin(115200);
    myServo.attach(servoPin);
}

void loop()
{
    myServo.write(0);
    delay(1500);
    myServo.write(90);
    delay(1500);
    myServo.write(180);
    delay(1500);
}
