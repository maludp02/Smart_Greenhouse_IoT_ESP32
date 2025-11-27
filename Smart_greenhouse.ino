/*
 * Smart Greenhouse IoT System
 * Main File
 */

#include "00_config.h"
#include "30_mqtt_manager.h"
#include "10_sensor_manager.h"
#include "12_actuator_manager.h"
#include "20_ventilation_logic.h"
#include "22_irrigation_logic.h"

// Global variables
operation_mode ventilation_mode = MODE_AUTOMATIC;
operation_mode irrigation_mode = MODE_AUTOMATIC;

// Current state of actuators
bool fan_current_state = false;

// Initialization of setpoint variables
int soil_moisture_threshold_1 = 30;
int soil_moisture_threshold_2 = 30;
int temperature_threshold_high = 25;  // Limiar mais alto para ativação
int temperature_threshold_low = 23;   // Lower threshold for deactivation

// --- CREDENTIALS  ---
const char *WIFI_SSID = "SEU_WIFI_NOME";       // <--- CHANGE HERE
const char *WIFI_PASSWORD = "SUA_SENHA_WIFI";  // <--- CHANGE HERE
const char *MQTT_SERVER_IP = "IP_DO_SEU_MQTT";   // <--- YOUR MQTT IP

void setup() {
    Serial.begin(115200);
    while (!Serial);
    Serial.println("\n--- Smart Greenhouse System Started ---");

    setup_sensors();
    setup_actuators();
    setup_wifi_mqtt(); 
    set_irrigation_mode(MODE_AUTOMATIC);
    set_ventilation_mode(MODE_AUTOMATIC);
}

void loop() {
    mqtt_loop(); // Keeps the MQTT connection active

    Serial.println("\n--- New verification cycle ---");

    // Reading sensor data
    float temperatura_para_publicar = read_temperature();
    int umidade_canteiro_1_para_publicar = read_soil_moisture(1);
    int umidade_canteiro_2_para_publicar = read_soil_moisture(2);

    // Publishing sensor data
    if (umidade_canteiro_1_para_publicar != -1) {
        publish_sensor_data(1, temperatura_para_publicar, umidade_canteiro_1_para_publicar);
    } else {
        Serial.println("Sensor 1 com problema - não publicando dados do canteiro 1");
    }
    
    if (umidade_canteiro_2_para_publicar != -1) {
        publish_sensor_data(2, temperatura_para_publicar, umidade_canteiro_2_para_publicar);
    } else {
        Serial.println("Sensor 2 com problema - não publicando dados do canteiro 2");
    }

    // Irrigation Logic
    if (irrigation_mode == MODE_AUTOMATIC) {
        check_and_control_irrigation();
    }
    
    // Ventilation Logic
    if (ventilation_mode == MODE_AUTOMATIC) {
        check_and_control_ventilation();
    }

    Serial.print("Aguardando ");
    delay(300);
}