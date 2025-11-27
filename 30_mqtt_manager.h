#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

void setup_wifi_mqtt();
void mqtt_loop();
void publish_sensor_data(int canteiro_id, float temperatura, int umidade_solo);
void publish_actuator_status(const char* actuator, const char* status);
#endif