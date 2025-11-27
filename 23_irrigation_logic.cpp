#include "22_irrigation_logic.h"
#include "10_sensor_manager.h"
#include "12_actuator_manager.h"
#include "00_config.h"

static void run_irrigation_physical_cycle(bool activate_zone_1, bool activate_zone_2) 
{
    """This function performs the physical irrigation cycle for the specified zones. It activates the valves and pump as needed,
    waits for the defined irrigation duration, and then deactivates the valves and pump."""

    if (!activate_zone_1 && !activate_zone_2) return;

    if (activate_zone_1) control_valve(1, true);
    if (activate_zone_2) control_valve(2, true);

    delay(500);
    control_pump(true);
    delay(irrigation_duration);
    control_pump(false);
    delay(500);

    if (activate_zone_1) control_valve(1, false);
    if (activate_zone_2) control_valve(2, false);
    
}

void check_and_control_irrigation() 
{
    """This function checks the soil moisture levels for both zones and initiates irrigation if the levels are below the defined thresholds.""" 

    int umidity_1 = read_soil_moisture(1);
    delay(100);
    int umidity_2 = read_soil_moisture(2);

    bool zone_1_needs_water = (umidity_1 != -1) && (umidity_1 < soil_moisture_threshold_1);
    bool zone_2_needs_water = (umidity_2 != -1) && (umidity_2 < soil_moisture_threshold_2);

    if (!zone_1_needs_water && !zone_2_needs_water) return;

    run_irrigation_physical_cycle(zone_1_needs_water, zone_2_needs_water);

}

void set_irrigation_mode(operation_mode new_mode) 
{
    """This function sets the irrigation mode and turns off all irrigation actuators when the mode changes."""  

    if (new_mode == irrigation_mode) return;
    irrigation_mode = new_mode;
    control_pump(false);
    control_valve(1, false);
    control_valve(2, false);

}

void run_manual_irrigation_for_zone(int zone_number) 
{
    """This function allows manual irrigation for a specified zone when in manual mode."""  

    if (irrigation_mode != MODE_MANUAL) return;
    if (zone_number == 1) run_irrigation_physical_cycle(true, false);
    else run_irrigation_physical_cycle(false, true);

}