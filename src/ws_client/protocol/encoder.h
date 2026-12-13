#pragma once

#include "packet.h"

class Encoder
{
public:
    static String encode(Packet &packet);

private:
    static String packetTypeToString(PacketType type);
};