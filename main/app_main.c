#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "wifi_manager.h"
#include "mqtt_client.h"
#include "sensor_sim.h"
#include "datalogger.h"
#include "rs232_driver.h"

static const char *TAG = "MAIN";

void app_main(void)
{
    ESP_LOGI(TAG, "Gateway RS232 MQTT - inicio");

    // Inits
    wifi_init_sta();

    // datalogger (SPIFFS)
    datalogger_init();

    // mqtt
    mqtt_app_start();

    // rs232 driver stub (no bloqueo)
    rs232_init();

    vTaskDelay(pdMS_TO_TICKS(2000)); // dar tiempo a conectar WiFi/MQTT

    while (1) {
        sensor_data_t data = simulate_sensors();

        // publicar por MQTT
        mqtt_publish_sensor_data(data);

        // guardar en CSV en SPIFFS
        datalogger_append_csv(data);

        // debug log
        ESP_LOGI(TAG, "Enviado temp=%.2f C pres=%.3f bar", data.temperatura, data.presion);

        vTaskDelay(pdMS_TO_TICKS(1000)); // 1s
    }
}
