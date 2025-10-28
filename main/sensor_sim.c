#include "sensor_sim.h"
#include "esp_log.h"
#include <stdlib.h>
#include <time.h>

static const char *TAG = "SENSOR_SIM";

sensor_data_t simulate_sensors(void)
{
    static int init = 0;
    if (!init) {
        srand((unsigned) time(NULL));
        init = 1;
        ESP_LOGI(TAG, "Sensor simulation seed initialized");
    }
    sensor_data_t d;

    // Temperatura realista 20.0 - 80.0 con ruido
    float baseT = 45.0; // valor base
    float noiseT = ((rand() % 200) - 100) / 100.0f; // +/-1.0
    d.temperatura = baseT + noiseT + ((rand() % 1000) / 1000.0f - 0.5f) * 5.0f;

    // Presion 1.0 - 5.0 bar con ruido
    float baseP = 2.5;
    float noiseP = ((rand() % 200) - 100) / 1000.0f;
    d.presion = baseP + noiseP + ((rand() % 500) / 1000.0f);

    // timestamp epoch (segundos)
    d.timestamp = (unsigned long) time(NULL);

    return d;
}
