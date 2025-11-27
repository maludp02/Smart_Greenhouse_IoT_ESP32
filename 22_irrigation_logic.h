#pragma once
#include "00_config.h"

void check_and_control_irrigation();
void set_irrigation_mode(operation_mode new_mode);
void run_manual_irrigation_for_zone(int zone_number);