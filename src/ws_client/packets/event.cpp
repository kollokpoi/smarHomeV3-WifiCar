#include "event.h"

Packet EventPacket::create(
    String event,
    JsonDocument payload)
{
    Packet packet;

    packet.type =
        PacketType::EVENT;

    packet.event =
        event;

    packet.payload =
        payload;

    return packet;
}