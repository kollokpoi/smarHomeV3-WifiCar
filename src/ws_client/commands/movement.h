#pragma once

#include "../protocol/packet.h"
#include "../../driver/driver.h"

class MovementCommand
{
public:
    static void init(Driver *driver);

    static bool handle(Packet &packet);

private:
    static Driver *driver;
};