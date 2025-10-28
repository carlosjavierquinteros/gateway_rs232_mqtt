#pragma once
#include "sensor_sim.h"

void datalogger_init(void);
void datalogger_append_csv(sensor_data_t data);
