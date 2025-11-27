#pragma once 

void setup_actuators();
void control_pump (bool is_on);
void control_valve (int valve_number, bool is_on);
void control_fan (bool is_on);