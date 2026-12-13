#include "response.h"

Packet ResponsePacket::create(
    const String &id,
    bool success,
    const String &error,
    bool cast)
{
    Packet packet;

    packet.type =
        PacketType::RESPONSE;

    packet.id =
        id;

    packet.success =
        success;

    packet.error =
        error;

    packet.cast =
        cast;

    return packet;
}