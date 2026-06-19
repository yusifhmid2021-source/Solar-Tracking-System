#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <WiFi.h>
#include <PubSubClient.h>

class MQTTManager {
public:
    MQTTManager(const char* server, int port);

    void begin(const char* ssid, const char* password);
    void loop();

    void publish(const char* topic, const char* msg);
    void subscribe(const char* topic);

    void setCallback(void (*callback)(char*, byte*, unsigned int));

private:
    WiFiClient espClient;
    PubSubClient client;

    const char* mqtt_server;
    int mqtt_port;

    const char* ssid;
    const char* password;

    void (*userCallback)(char*, byte*, unsigned int);

    enum WiFiState {
        WIFI_IDLE,
        WIFI_CONNECTING,
        WIFI_CONNECTED
    };

    WiFiState wifiState = WIFI_IDLE;

    unsigned long wifiTimer = 0;
    unsigned long mqttTimer = 0;

    const unsigned long WIFI_RETRY_INTERVAL = 5000;
    const unsigned long MQTT_RETRY_INTERVAL = 3000;

    void handleWiFi();
    void handleMQTT();
    void reconnectMQTT();
};

#endif