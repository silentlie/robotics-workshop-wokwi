#include <Arduino.h>
#include <TM1637TinyDisplay.h>

const int ledRedPin = 13;
const int ledYellowPin = 12;
const int ledGreenPin = 14;

const int pirPin = 27;
const int buzzerPin = 26;
const int buttonPin = 25;

const int clkPin = 22;
const int dioPin = 23;

const unsigned long baseWalkTime = 10000;
const unsigned long maxWalkTime = 15000;
const unsigned long bonusPerPerson = 2000;
const unsigned long triggerBounceTime = 200;
const unsigned long redMinTime = 10000;
const unsigned long yellowTime = 2000;
const unsigned long alarmTime = 5000;

unsigned long elapsedStartTime = 0;
unsigned long lastMotionTriggerTime = 0;
bool motionTriggered = false;
int motionCount = 0;
int alarmThreshold = 30;
int lastDisplayedValue = -1;
bool isShowCustomSegments = false;

enum State
{
    RED,
    YELLOW,
    GREEN,
    ALARM
};

State currentState = RED;
TM1637TinyDisplay display(clkPin, dioPin);

void setup()
{
    Serial.begin(115200);
    pinMode(ledRedPin, OUTPUT);
    pinMode(ledYellowPin, OUTPUT);
    pinMode(ledGreenPin, OUTPUT);
    pinMode(pirPin, INPUT);
    pinMode(buzzerPin, OUTPUT);
    pinMode(buttonPin, INPUT_PULLUP);
    display.setBrightness(7);
    display.clear();
    enterState(currentState);
}

void loop()
{
    unsigned long now = millis();
    unsigned long elapsedTime = now - elapsedStartTime;
    bool motionDetected = digitalRead(pirPin) == HIGH || (digitalRead(buttonPin) == LOW);

    if (motionDetected && !motionTriggered)
    {
        if (now - lastMotionTriggerTime > triggerBounceTime)
        {
            lastMotionTriggerTime = now;
            motionCount++;
            Serial.print("Motion detected! Count: ");
            Serial.println(motionCount);
        }
        motionTriggered = true;
    }
    else if (!motionDetected)
    {
        motionTriggered = false;
    }

    switch (currentState)
    {
    case RED:
        if (motionCount >= alarmThreshold)
        {
            enterState(ALARM);
        }
        else if (motionCount > 0 && elapsedTime >= redMinTime)
        {
            enterState(GREEN);
        }
        else if (elapsedTime < redMinTime)
        {
            int timeLeft = toSeconds(redMinTime - elapsedTime);
            if (timeLeft != lastDisplayedValue)
            {
                lastDisplayedValue = timeLeft;
                display.showNumberDec(timeLeft);
            }
        }
        else if (!isShowCustomSegments)
        {
            uint8_t segments[] = {0x40, 0x40, 0x40, 0x40};
            display.setSegments(segments);
            isShowCustomSegments = true;
        }
        break;
    case GREEN:
    {
        if (motionCount >= alarmThreshold)
        {
            enterState(ALARM);
        }
        unsigned long walkTime = baseWalkTime + motionCount * bonusPerPerson;
        if (walkTime > maxWalkTime)
        {
            walkTime = maxWalkTime;
        }
        if (elapsedTime >= walkTime)
        {
            enterState(YELLOW);
        }
        else
        {
            int timeLeft = toSeconds(walkTime - elapsedTime);
            if (timeLeft != lastDisplayedValue)
            {
                lastDisplayedValue = timeLeft;
                display.showNumberDec(timeLeft);
            }
        }
        break;
    }
    case YELLOW:
        if (motionCount >= alarmThreshold)
        {
            enterState(ALARM);
        }
        if (elapsedTime >= yellowTime)
        {
            enterState(RED);
        }
        else
        {
            int timeLeft = toSeconds(yellowTime - elapsedTime);
            if (timeLeft != lastDisplayedValue)
            {
                lastDisplayedValue = timeLeft;
                display.showNumberDec(timeLeft);
            }
        }

        break;
    case ALARM:
        digitalWrite(buzzerPin, (now / 500) % 2 == 0 ? HIGH : LOW);
        if (elapsedTime >= alarmTime)
        {
            enterState(RED);
        }
        else
        {
            int timeLeft = toSeconds(alarmTime - elapsedTime);
            if (timeLeft != lastDisplayedValue)
            {
                lastDisplayedValue = timeLeft;
                display.showNumberDec(timeLeft);
            }
        }
        break;
    default:
        enterState(RED);
        break;
    }
}

void enterState(State newState)
{
    currentState = newState;
    Serial.print("Entering state: ");
    Serial.println(toString(newState));
    elapsedStartTime = millis();
    digitalWrite(ledRedPin, newState == RED || newState == ALARM ? HIGH : LOW);
    digitalWrite(ledYellowPin, newState == YELLOW ? HIGH : LOW);
    digitalWrite(ledGreenPin, newState == GREEN ? HIGH : LOW);
    display.clear();
    isShowCustomSegments = false;
    if (newState == RED)
    {
        motionCount = 0;
    }
    if (newState != ALARM)
    {
        digitalWrite(buzzerPin, LOW);
    }
}

String toString(State s)
{
    switch (s)
    {
    case RED:
        return "RED";
    case YELLOW:
        return "YELLOW";
    case GREEN:
        return "GREEN";
    case ALARM:
        return "ALARM";
    default:
        return "UNKNOWN";
    }
}

int toSeconds(unsigned long ms)
{
    return (ms + 999) / 1000;
}