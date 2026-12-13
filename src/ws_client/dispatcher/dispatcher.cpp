#include "dispatcher.h"

#include "../commands/movement.h"

#include <Arduino.h>

Packet Dispatcher::dispatch(Packet &packet)
{
    Packet response;
    response.type = PacketType::RESPONSE;
    response.id = packet.id;
    response.success = false;
    response.cast = false;

    if (packet.type != PacketType::REQUEST)
    {
        return response;
    }

    Serial.print("Dispatching action: ");
    Serial.println(packet.action);

    response.payload = packet.payload;
    if (packet.action == "movement")
    {
        response.success = MovementCommand::handle(packet);
        response.event = packet.action;
        response.cast = true;
    }
    else
    {
        response.error = "Unknown command: " + packet.action;
        Serial.println(response.error);
    }

    return response;
}