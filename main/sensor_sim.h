#pragma once

typedef struct {
    float temperatura;
    float presion;
    unsigned long timestamp;
} sensor_data_t;

sensor_data_t simulate_sensors(void);
