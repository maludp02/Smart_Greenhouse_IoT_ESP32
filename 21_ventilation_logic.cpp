#include "20_ventilation_logic.h"
#include "10_sensor_manager.h"
#include "12_actuator_manager.h"
#include "00_config.h"

void check_and_control_ventilation()
{
    """This function checks the current temperature and controls the fan based on the defined thresholds."""

    float current_temp = read_temperature();
    if (current_temp == -999.0) return;

    if (current_temp >= temperature_threshold_high) 
    {
        control_fan(true);
        
    } else if (current_temp <= temperature_threshold_low) 
    {
        control_fan(false);
    }
}

void set_ventilation_mode(operation_mode new_mode) 
{
    """This function sets the ventilation mode and turns off the fan when the mode changes."""  

    if (new_mode == ventilation_mode) return;

    ventilation_mode = new_mode;
    control_fan(false);
}

void set_fan_manual_state(bool is_on) 
{
    """This function allows manual control of the fan when in manual mode."""

    if (ventilation_mode != MODE_MANUAL) return;
    control_fan(is_on);
    if(is_on) 
    {
        delay(manual_fan_delay);
        control_fan(false);
    }
}