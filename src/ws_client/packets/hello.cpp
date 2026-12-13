#include "hello.h"


Packet HelloPacket::create(
    const String &deviceId,
    const String &name,
    const String &model,
    const String &version)
{
    Packet packet;

    packet.type =
        PacketType::HELLO;


    packet.payload["deviceId"] =
        deviceId;

    packet.payload["name"] =
        name;

    packet.payload["model"] =
        model;

    packet.payload["version"] =
        version;


    return packet;
}