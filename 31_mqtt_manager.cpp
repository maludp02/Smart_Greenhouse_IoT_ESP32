#include "30_mqtt_manager.h"
#include "00_config.h"
#include "20_ventilation_logic.h"
#include "22_irrigation_logic.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

WiFiClientSecure secure_client;
PubSubClient mqtt_client(secure_client);
long last_reconnect_attempt = 0;

// CERTIFICADO (MANTIDO ORIGINAL)
const char *ca_cert = 
    "SEU CERTIFICADO AQUI"; // <--- CHANGE HERE

void callback(char *topic, byte *payload, unsigned int length) 
{
    """This function handles incoming MQTT messages and updates system modes and manual actuator states accordingly."""

    StaticJsonDocument<200> doc;
    deserializeJson(doc, payload, length);

    if (String(topic) == "estufa/comando/modo") 
    {
        String mode = doc["mode"];
        if (mode == "manual") {
            set_irrigation_mode(MODE_MANUAL);
            set_ventilation_mode(MODE_MANUAL);
        } else if (mode == "automatico") {
            set_irrigation_mode(MODE_AUTOMATIC);
            set_ventilation_mode(MODE_AUTOMATIC);
        }
    }
    
    if (String(topic) == "estufa/comando/manual") 
    {
        String atuador = doc["atuador"];
        atuador.trim();
        if (atuador == "Ventilador") set_fan_manual_state(true);
        else if (atuador == "Válvula_1") run_manual_irrigation_for_zone(1);
        else if (atuador == "Válvula_2") run_manual_irrigation_for_zone(2);
    }

    if (String(topic).startsWith("estufa/comando/setpoints/")) 
    {
        // Lógica de setpoints mantida (simplificada para exibição)
        int canteiro_id = String(topic).substring(String(topic).lastIndexOf('/') + 1).toInt();
        if (doc.containsKey("temp_max")) temperature_threshold_high = doc["temp_max"];
        if (doc.containsKey("temp_min")) temperature_threshold_low = doc["temp_min"];
        if (canteiro_id == 1 && doc.containsKey("umidade_solo_min")) soil_moisture_threshold_1 = doc["umidade_solo_min"];
        if (canteiro_id == 2 && doc.containsKey("umidade_solo_min")) soil_moisture_threshold_2 = doc["umidade_solo_min"];
    }
}

void reconnect_mqtt() 
{
    """This function attempts to reconnect to the MQTT broker and subscribes to necessary topics upon successful connection."""
    if (mqtt_client.connect("ESP32_Estufa", "estufa/status", 1, true, "{\"status\":\"offline\"}")) {
        Serial.println("MQTT Conectado!");
        mqtt_client.subscribe("estufa/comando/setpoints/+");
        mqtt_client.subscribe("estufa/comando/manual");
        mqtt_client.subscribe("estufa/comando/modo");
    }
}

void setup_wifi_mqtt() 
{
    """This function sets up the WiFi and MQTT connections, including SSL/TLS configuration for secure communication."""    

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) delay(500);
    
    configTime(-3 * 3600, 0, "pool.ntp.org");
    secure_client.setCACert(ca_cert);
    mqtt_client.setServer(MQTT_SERVER_IP, MQTT_PORT);
    mqtt_client.setCallback(callback);
    mqtt_client.setBufferSize(1024);
}

void mqtt_loop() 
{
    """This function maintains the MQTT connection and processes incoming messages."""
    if (!mqtt_client.connected()) 
    {
        long now = millis();
        
        if (now - last_reconnect_attempt > 5000) 
        {
            last_reconnect_attempt = now;
            reconnect_mqtt();
        }
    }
    mqtt_client.loop();
}

void publish_sensor_data(int canteiro_id, float temperatura, int umidade_solo) 
{
    """This function publishes sensor data to the MQTT broker."""
    if (!mqtt_client.connected()) return;
    StaticJsonDocument<200> doc;
    doc["temperatura"] = temperatura;
    doc["umidade_solo"] = umidade_solo;
    char buffer[200];
    serializeJson(doc, buffer);
    char topic[50];
    sprintf(topic, "estufa/dados/canteiro/%d", canteiro_id);
    mqtt_client.publish(topic, buffer);
}

void publish_actuator_status(const char* actuator, const char* status) 
{
    """This function publishes actuator status to the MQTT broker."""

    if (!mqtt_client.connected()) return;
    StaticJsonDocument<200> doc;
    doc["atuador"] = actuator;
    doc["estado"] = status;
    char buffer[200];
    serializeJson(doc, buffer);
    mqtt_client.publish("estufa/atuadores/status", buffer);
}