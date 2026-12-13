#include "decoder.h"

bool Decoder::decode(
    const String &data,
    Packet &packet)
{
    JsonDocument doc;

    DeserializationError error =
        deserializeJson(
            doc,
            data);

    if (error)
    {
        return false;
    }

    const char *type =
        doc["type"];

    if (!type)
    {
        return false;
    }

    packet.type =
        packetTypeFromString(type);

    if (packet.type == PacketType::UNKNOWN)
    {
        return false;
    }

    packet.id =
        doc["id"] | "";

    packet.action =
        doc["action"] | "";

    packet.event =
        doc["event"] | "";

    packet.success =
        doc["success"] | false;

    packet.error =
        doc["error"] | "";

    packet.cast =
        doc["cast"] | false;

    if (doc["payload"].is<JsonObject>())
    {
        packet.payload.clear();

        packet.payload =
            doc["payload"];
    }

    return true;
}

PacketType Decoder::packetTypeFromString(
    const String &type)
{
    if (type == "hello")
        return PacketType::HELLO;

    if (type == "heartbeat")
        return PacketType::HEARTBEAT;

    if (type == "request")
        return PacketType::REQUEST;

    if (type == "response")
        return PacketType::RESPONSE;

    if (type == "event")
        return PacketType::EVENT;

    return PacketType::UNKNOWN;
}