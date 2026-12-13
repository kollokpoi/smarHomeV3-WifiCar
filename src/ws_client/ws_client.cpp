#include "ws_client.h"
#include "../config.h"
#include "mbedtls/base64.h"

WsClient::WsClient(
    const char *host,
    uint16_t port)
{
    this->host = host;
    this->port = port;

    deviceId = DEVICE_ID;
    deviceName = DEVICE_NAME;
    deviceModel = DEVICE_MODEL;
    deviceVersion = DEVICE_VERSION;

    camera = CameraWrap();
}

void WsClient::begin()
{
    client.onMessage(
        [this](WebsocketsMessage message)
        {
            onMessage(message);
        });

    connect();
}

void WsClient::connect()
{
    String url =
        "ws://" +
        host +
        ":" +
        String(port) +
        "/ws/device";

    Serial.print(
        "Connecting WS: ");

    Serial.println(url);

    if (
        client.connect(url))
    {
        connected = true;

        Serial.println(
            "WS connected");

        sendHello();
    }
    else
    {
        connected = false;

        Serial.println(
            "WS failed");
    }
}

void WsClient::loop()
{
    client.poll();
    if (connected && !client.available())
    {
        Serial.println(
            "WS disconnected");
        connected = false;
    }

    if (!connected)
    {
        connect();
        return;
    }

    unsigned long now =
        millis();

    if (now - lastHeartbeat > 30000)
    {
        sendHeartbeat();
        lastHeartbeat = now;
    }

    unsigned char *frameBuffer = camera.getFrameBuffer();
    if (!frameBuffer)
    {
        return;
    }

    int frameSize = camera.getFrameSize();
    if (frameSize <= 0)
    {
        return;
    }

    const size_t chunkSize = 2048;
    client.streamBinary();

    for (int offset = 0; offset < frameSize; offset += chunkSize)
    {
        size_t len = min((int)chunkSize, frameSize - offset);
        client.sendBinary((const char *)(frameBuffer + offset), len);
    }

    client.end();
}

void WsClient::send(
    const String &data)
{
    if (!connected)
        return;

    client.send(data);
}

void WsClient::send(
    Packet &packet)
{
    send(
        Encoder::encode(packet));
}

void WsClient::sendHello()
{
    Packet packet =
        HelloPacket::create(
            deviceId,
            deviceName,
            deviceModel,
            deviceVersion);

    send(packet);
}

void WsClient::sendHeartbeat()
{
    Packet packet =
        HeartbeatPacket::create();

    send(packet);
}

void WsClient::onMessage(
    WebsocketsMessage message)
{
    if (!message.isText())
        return;

    Packet packet;

    Serial.println(message.data());

    if (Decoder::decode(message.data(), packet))
    {
        Packet response = Dispatcher::dispatch(packet);
        send(response);
    }
}