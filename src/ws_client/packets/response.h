#pragma once

#include "../protocol/packet.h"

class ResponsePacket
{
public:
    static Packet create(
        const String &id,
        bool success,
        const String &error = "",
        bool cast = false);
};