
#include "12_actuator_manager.h"
#include "00_config.h"
#include "30_mqtt_manager.h"

// Initialization of actuators
void setup_actuators() 
{
    pinMode(water_pump_pin, OUTPUT);
    pinMode(fan_pin, OUTPUT);
    pinMode(valve_1_pin, OUTPUT);
    pinMode(valve_2_pin, OUTPUT);

    control_pump(false);
    control_valve(1,false);
    control_valve(2,false);
    control_fan(false);
    fan_current_state = false;
}


void control_pump(bool is_on) 
{

    """This function controls the water pump actuator. It sets the pump state to ON or OFF based on the is_on parameter
    and publishes the actuator status to the MQTT broker."""

    digitalWrite(water_pump_pin, is_on ? HIGH : LOW); 
    publish_actuator_status("Bomba", is_on ? "LIGADO" : "DESLIGADO");
}

void control_valve(int valve_number, bool is_on) 
{
    """This function controls a specific valve actuator. It sets the valve state to ON or OFF based on the is_on parameter
    and publishes the actuator status to the MQTT broker."""

    int pin_to_control = (valve_number == 1) ? valve_1_pin : valve_2_pin;
    digitalWrite(pin_to_control, is_on ? LOW: HIGH);
    
    char actuator_name[20];
    sprintf(actuator_name, "Válvula_%d", valve_number);
    publish_actuator_status(actuator_name, is_on ? "LIGADO" : "DESLIGADO");
}

void control_fan(bool is_on) 
{
    """This function controls the fan actuator. It sets the fan state to ON or OFF based on the is_on parameter
    and publishes the actuator status to the MQTT broker."""

    if (fan_current_state != is_on) 
    {
        fan_current_state = is_on;
        digitalWrite(fan_pin, is_on ? HIGH : LOW); 
        publish_actuator_status("Ventilador", is_on ? "LIGADO" : "DESLIGADO");
    }
}
