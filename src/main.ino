#include <Arduino.h>
#include <ESP32Servo.h>

Servo myServo;

const int servoPin = 23;
const int trigPin = 25;
const int echoPin = 33;
const int ledPin = 26;

void setup()
{
    Serial.begin(115200);
    myServo.attach(servoPin);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    pinMode(ledPin, OUTPUT);
}

void loop()
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    long duration = pulseIn(echoPin, HIGH);
    long distance = duration * 0.034 / 2;
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
    if (distance < 100) {
        Serial.println("Access granted");
        myServo.write(90);
            digitalWrite(ledPin, HIGH);
        delay(3000);
    }
    else {
        myServo.write(0);
        digitalWrite(ledPin, LOW);
    }
    delay(200);
}
