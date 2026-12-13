#include "movement.h"

#include <Arduino.h>
Driver *MovementCommand::driver = nullptr;

void MovementCommand::init(Driver *drv)
{
    driver = drv;

}

bool MovementCommand::handle(Packet &packet)
{
    if (!driver)
    {
        Serial.println("MovementCommand: no driver");
        return false;
    }
    bool isLeft =
        packet.payload["left"] | false;
    bool isRight =
        packet.payload["right"] | false;
    bool isForward =
        packet.payload["forward"] | false;
    bool isBackward =
        packet.payload["backward"] | false;

    if (isLeft)
        driver->left();
    if (isRight)
        driver->right();
    if (isBackward)
        driver->backward();
    if (isForward)
        driver->forward();
    if (!isLeft && !isRight)
        driver->stopTurn();
    if (!isForward && !isBackward)
        driver->stop();

    return true;
}