#include "encoder.h"

String Encoder::encode(Packet &packet)
{
    JsonDocument doc;

    doc["type"] = packetTypeToString(packet.type);

    if (!packet.id.isEmpty())
        doc["id"] = packet.id;

    if (!packet.action.isEmpty())
        doc["action"] = packet.action;

    if (!packet.event.isEmpty())
        doc["event"] = packet.event;

    if (!packet.payload.isNull())
        doc["payload"] = packet.payload;

    if (packet.type == PacketType::RESPONSE)
    {
        doc["success"] = packet.success;
        doc["cast"] = packet.cast;
        if (!packet.error.isEmpty())
            doc["error"] = packet.error;
    }

    String output;

    serializeJson(
        doc,
        output);

    return output;
}


String Encoder::packetTypeToString(PacketType type)
{
    switch(type)
    {
        case PacketType::HELLO:
            return "hello";

        case PacketType::HEARTBEAT:
            return "heartbeat";

        case PacketType::REQUEST:
            return "request";

        case PacketType::RESPONSE:
            return "response";

        case PacketType::EVENT:
            return "event";

        default:
            return "unknown";
    }
}