#include "10_sensor_manager.h"
#include "00_config.h"
#include <DHT.h>

DHT dht(temperature_sensor_pin, DHT22); 

// Inicialization of sensors
void setup_sensors() 
{
    Serial.println("Inicializando sensores...");
    pinMode(soil_sensor_1_pin, INPUT);
    pinMode(soil_sensor_2_pin, INPUT);
    dht.begin();
    delay(2000);
}

// Reading soil moisture from specified sensor
int read_soil_moisture(int sensor_number) 
{   
    """This function reads the soil moisture from the specified sensor (1 or 2),
    performs calibration, and returns the moisture percentage. If the sensor is disconnected or returns an invalid value,
    it returns -1 to indicate an error."""

    if (sensor_number < 1 || sensor_number > 2) return -1; 
    
    int pin_to_read = (sensor_number == 1) ? soil_sensor_1_pin : soil_sensor_2_pin;
    int wet_cal = (sensor_number == 1) ? soil_sensor_1_wet : soil_sensor_2_wet;
    int dry_cal = (sensor_number == 1) ? soil_sensor_1_dry : soil_sensor_2_dry;

    int raw_value = analogRead(pin_to_read);
    
    if (raw_value < 100 || raw_value > 4000) {
        Serial.print("ERRO: Sensor desconectado! Raw: ");
        Serial.println(raw_value);
        return -1;
    }
    
    int humidity_percent = map(raw_value, dry_cal, wet_cal, 100, 0);
    return constrain(humidity_percent, 0, 100);
}


// Reading temperature from DHT22 sensor
float read_temperature()
 {
    """This function reads the temperature from the DHT22 sensor. It includes a debounce mechanism to avoid rapid successive readings.
    If the reading fails, it returns -999.0 to indicate an error."""
    
    static unsigned long last_reading = 0;
    unsigned long current_time = millis();
    
    if (current_time - last_reading < 2000) return -999.0; // Evita leitura muito rápida
    
    float temperature = dht.readTemperature();
    if (isnan(temperature)) return -999.0;

    last_reading = millis();
    return temperature;
}