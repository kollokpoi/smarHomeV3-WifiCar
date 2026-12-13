#pragma once
#include <IPAddress.h>

#define HUB_IP "192.168.0.3"
#define HUB_PORT 3000

#define DEBUG_LED_PIN 2 


#define RIGHT_PIN  32
#define LEFT_PIN  33
#define FORWARD_PIN  18
#define BACKWARD_PIN  21
#define SERVO_PIN  15

#define STATIC_IP       IPAddress(192, 168, 0, 16)
#define GATEWAY         IPAddress(192, 168, 0, 1)
#define SUBNET          IPAddress(255, 255, 255, 0)
#define DNS_PRIMARY     IPAddress(8, 8, 8, 8)

#define WIFI_SSID       "kollokpoi"
#define WIFI_PASSWORD   "12332155"
#define HOSTNAME        "wifiCar"

#define DEVICE_ID "wifi-car-001"
#define DEVICE_NAME "Тачка"
#define DEVICE_MODEL "esp32-car"
#define DEVICE_VERSION "1.0"

#define IS_DEBUG false