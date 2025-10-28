#include "datalogger.h"
#include "esp_log.h"
#include "esp_vfs_spiffs.h"
#include <stdio.h>

static const char *TAG = "DATALOGGER";
#define SPIFFS_BASE_PATH "/spiffs"
#define CSV_PATH SPIFFS_BASE_PATH"/sensors.csv"

void datalogger_init(void)
{
    ESP_LOGI(TAG, "Inicializando SPIFFS...");
    esp_vfs_spiffs_conf_t conf = {
        .base_path = SPIFFS_BASE_PATH,
        .partition_label = NULL,
        .max_files = 5,
        .format_if_mount_failed = true
    };
    esp_err_t ret = esp_vfs_spiffs_register(&conf);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error al montar SPIFFS: %s", esp_err_to_name(ret));
        return;
    }
    size_t total = 0, used = 0;
    esp_spiffs_info(NULL, &total, &used);
    ESP_LOGI(TAG, "SPIFFS montado. Total: %d, Used: %d", total, used);

    // Si no existe, crear cabecera del CSV
    FILE* f = fopen(CSV_PATH, "a");
    if (f) {
        // Si vacío, escribir header: comprobamos tamaño
        fseek(f, 0, SEEK_END);
        long sz = ftell(f);
        if (sz == 0) {
            fprintf(f, "timestamp,temperatura,presion\n");
            fflush(f);
        }
        fclose(f);
    } else {
        ESP_LOGW(TAG, "No se pudo abrir %s para append", CSV_PATH);
    }
}

void datalogger_append_csv(sensor_data_t data)
{
    FILE* f = fopen(CSV_PATH, "a");
    if (!f) {
        ESP_LOGE(TAG, "No se pudo abrir CSV para escribir");
        return;
    }
    // Formato CSV simple
    fprintf(f, "%lu,%.2f,%.3f\n", data.timestamp, data.temperatura, data.presion);
    fflush(f);
    fclose(f);
    ESP_LOGD(TAG, "Datos guardados en CSV: %lu,%.2f,%.3f", data.timestamp, data.temperatura, data.presion);
}
