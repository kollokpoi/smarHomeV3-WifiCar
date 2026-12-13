#pragma once

#include "../protocol/packet.h"

class HelloPacket
{
public:
    static Packet create(
        const String &deviceId,
        const String &name,
        const String &model,
        const String &version);
};