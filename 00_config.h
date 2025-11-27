#pragma once 

// --- PINOUT DEFINITIONS ---
// Sensores
const int soil_sensor_1_pin = 32;
const int soil_sensor_2_pin = 33;
const int temperature_sensor_pin = 23;

// Atuadores
const int water_pump_pin = 26;
const int fan_pin = 22;
const int valve_1_pin = 04;
const int valve_2_pin = 16;

// --- DEFINITION OF OPERATION MODE ---
enum operation_mode {
    MODE_AUTOMATIC,
    MODE_MANUAL
};

// --- GLOBAL VARIABLES ---
extern operation_mode ventilation_mode;
extern operation_mode irrigation_mode;
extern bool fan_current_state;

//--- CALIBRATION VALUES ---
const int soil_sensor_1_dry = 1379;
const int soil_sensor_1_wet = 2286;
const int soil_sensor_2_dry = 1371;
const int soil_sensor_2_wet = 2313;

// --- SYSTEM PARAMETERS ---
extern int soil_moisture_threshold_1;
extern int soil_moisture_threshold_2;
extern int temperature_threshold_high;
extern int temperature_threshold_low;

// Timings
const unsigned long irrigation_duration = 5000;
const unsigned long loop_delay = 1000;
const unsigned long manual_fan_delay = 10000;

// --- WIFI & MQTT CONFIG ---
extern const char *WIFI_SSID;
extern const char *WIFI_PASSWORD;
extern const char *MQTT_SERVER_IP;
const int MQTT_PORT = 8883;
const int MQTT_PORT_INSECURE = 1883;