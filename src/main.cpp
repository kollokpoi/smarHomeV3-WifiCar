#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "ws_client/ws_client.h"
#include "ws_client/commands/movement.h"

WsClient *wsClient = nullptr;
void setup()
{
    Serial.begin(115200);
    pinMode(RIGHT_PIN, OUTPUT);
    pinMode(LEFT_PIN, OUTPUT);
    pinMode(FORWARD_PIN, OUTPUT);
    pinMode(BACKWARD_PIN, OUTPUT);

    WiFi.config(
        STATIC_IP,
        GATEWAY,
        SUBNET,
        DNS_PRIMARY);
    WiFi.setHostname(
        HOSTNAME);
    WiFi.begin(
        WIFI_SSID,
        WIFI_PASSWORD);

    while (
        WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
        digitalWrite(
            DEBUG_LED_PIN,
            !digitalRead(DEBUG_LED_PIN));
    }

    Serial.println();
    Serial.print(
        "WiFi IP: ");
    Serial.println(
        WiFi.localIP());

    wsClient =
        new WsClient(
            HUB_IP,
            HUB_PORT);
    wsClient->begin();
    Serial.println(
        "Device ready");

    Driver driver;
    MovementCommand::init(
        &driver);
}

void loop()
{
    if (wsClient)
    {
        wsClient->loop();
    }
    delay(1);
}