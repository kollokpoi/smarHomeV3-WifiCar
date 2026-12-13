#pragma once

#include "../protocol/packet.h"

class HeartbeatPacket
{
public:
    static Packet create();
};