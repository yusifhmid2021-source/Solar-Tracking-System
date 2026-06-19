#include "MQTTManager.h"

MQTTManager::MQTTManager(const char* server, int port)
: client(espClient) {
    mqtt_server = server;
    mqtt_port = port;
}

void MQTTManager::begin(const char* ssid_, const char* password_) {
    ssid = ssid_;
    password = password_;

    WiFi.mode(WIFI_STA);
    WiFi.disconnect();

    wifiState = WIFI_CONNECTING;
    wifiTimer = millis();
}

void MQTTManager::setCallback(void (*callback)(char*, byte*, unsigned int)) {
    userCallback = callback;
    client.setCallback(callback);
}

void MQTTManager::loop() {
    handleWiFi();

    if (wifiState == WIFI_CONNECTED) {
        handleMQTT();
        client.loop();
    }
}

/* ===================== WIFI HANDLER ===================== */
void MQTTManager::handleWiFi() {

    if (wifiState == WIFI_CONNECTING) {

        if (WiFi.status() == WL_CONNECTED) {
            wifiState = WIFI_CONNECTED;

            client.setServer(mqtt_server, mqtt_port);
        }
        else if (millis() - wifiTimer > WIFI_RETRY_INTERVAL) {
            WiFi.begin(ssid, password);
            wifiTimer = millis();
        }
    }
}

/* ===================== MQTT HANDLER ===================== */
void MQTTManager::handleMQTT() {

    if (!client.connected()) {

        if (millis() - mqttTimer > MQTT_RETRY_INTERVAL) {
            reconnectMQTT();
            mqttTimer = millis();
        }
    }
}

/* ===================== MQTT RECONNECT ===================== */
void MQTTManager::reconnectMQTT() {
    String clientId = "ESP32-";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    Serial.print("[MQTT] Attempting connection... ");

    if (client.connect(clientId.c_str())) {
        Serial.println("CONNECTED! ✅");
        
        // تفعيل الاشتراك فوراً هنا
        client.subscribe("solar/cmd/mode");
        client.subscribe("solar/cmd/angle");
        Serial.println("[MQTT] Subscribed to commands.");
    } else {
        Serial.print("FAILED, rc = ");
        Serial.println(client.state());
    }
}

/* ===================== PUBLISH ===================== */
void MQTTManager::publish(const char* topic, const char* msg) {
    if (client.connected()) {
        client.publish(topic, msg);
    }
}

/* ===================== SUBSCRIBE ===================== */
void MQTTManager::subscribe(const char* topic) {
    if (client.connected()) {
        client.subscribe(topic);
    }
}