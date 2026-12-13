#pragma once

#include "../protocol/packet.h"

class Dispatcher
{
public:
    static Packet dispatch(Packet &packet);
};