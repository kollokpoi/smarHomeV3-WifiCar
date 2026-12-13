#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

enum class PacketType
{
    HELLO,
    HEARTBEAT,
    REQUEST,
    RESPONSE,
    EVENT,
    UNKNOWN
};

struct Packet
{
    PacketType type = PacketType::UNKNOWN;

    String id;

    String action;

    String event;

    JsonDocument payload;

    bool success = false;

    String error;

    bool cast = false;
};