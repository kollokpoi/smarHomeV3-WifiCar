#include "Arduino.h"
#include "driver.h"
#include "../config.h"

void Driver::right()
{
    if (IS_DEBUG)
    {
        Serial.println("IM right");
        return;
    }

    digitalWrite(RIGHT_PIN, HIGH);
    digitalWrite(LEFT_PIN, LOW);
}
void Driver::left()
{
    if (IS_DEBUG)
    {
        Serial.println("IM left");
        return;
    }
    digitalWrite(RIGHT_PIN, LOW);
    digitalWrite(LEFT_PIN, HIGH);
}
void Driver::forward()
{
    if (IS_DEBUG)
    {
        Serial.println("IM forw");
        return;
    }
    digitalWrite(BACKWARD_PIN, LOW);
    digitalWrite(FORWARD_PIN, HIGH);
}
void Driver::backward()
{
    if (IS_DEBUG)
    {
        Serial.println("IM back");
        return;
    }
    digitalWrite(BACKWARD_PIN, HIGH);
    digitalWrite(FORWARD_PIN, LOW);
}
void Driver::stop()
{
    if (IS_DEBUG)
    {
        Serial.println("IM stop");
        return;
    }
    isForward = false;
    isBackward = false;
    digitalWrite(FORWARD_PIN, isForward);
    digitalWrite(BACKWARD_PIN, isBackward);
}
void Driver::stopTurn()
{
    if (IS_DEBUG)
    {
        Serial.println("IM stop rot");
        return;
    }
    isLeft = false;
    isRight = false;
    digitalWrite(RIGHT_PIN, isRight);
    digitalWrite(LEFT_PIN, isLeft);
}