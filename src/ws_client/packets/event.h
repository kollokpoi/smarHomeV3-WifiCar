#pragma once

#include "../protocol/packet.h"

class EventPacket
{
public:
    static Packet create(
        String event,
        JsonDocument payload);
};