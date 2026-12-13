#pragma once

#include "packet.h"

class Decoder
{
public:
    static bool decode(
        const String &data,
        Packet &packet);

private:
    static PacketType packetTypeFromString(
        const String &type);
};