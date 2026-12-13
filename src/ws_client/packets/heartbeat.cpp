#include "heartbeat.h"


Packet HeartbeatPacket::create()
{
    Packet packet;

    packet.type =
        PacketType::HEARTBEAT;

    return packet;
}