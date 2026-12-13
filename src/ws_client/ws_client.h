#pragma once

#include <Arduino.h>
#include <ArduinoWebsockets.h>

#include "protocol/packet.h"
#include "protocol/encoder.h"
#include "protocol/decoder.h"

#include "dispatcher/dispatcher.h"

#include "packets/hello.h"
#include "packets/heartbeat.h"
#include "camera/cameraWrap.h"


using namespace websockets;


class WsClient
{
public:

    WsClient(
        const char *host,
        uint16_t port);


    void begin();

    void loop();


    void send(
        const String &data);


    void send(
        Packet &packet);


private:

    WebsocketsClient client;
    CameraWrap camera;


    String host;

    uint16_t port;


    bool connected = false;


    unsigned long lastHeartbeat = 0;


    String deviceId;
    String deviceName;
    String deviceModel;
    String deviceVersion;


    void connect();

    void onMessage(
        WebsocketsMessage message);


    void sendHello();

    void sendHeartbeat();
};