#include "esp_system.h"
#include "esp_chip_info.h"
#include "esp_log.h"

#define LOG_TAG_MAIN "CORE"

void log_system_info(void)
{
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);

    const char *model;
    switch (chip_info.model) {
        case CHIP_ESP32:   model = "ESP32"; break;
        case CHIP_ESP32S2: model = "ESP32-S2"; break;
        case CHIP_ESP32S3: model = "ESP32-S3"; break;
        case CHIP_ESP32C3: model = "ESP32-C3"; break;
        case CHIP_ESP32H2: model = "ESP32-H2"; break;
        default:           model = "UNKNOWN"; break;
    }

    ESP_LOGI(LOG_TAG_MAIN,
             "Chip Model: %s, Cores: %d, Features: WiFi%s%s, Revision: %d",
             model,
             chip_info.cores,
             (chip_info.features & CHIP_FEATURE_BT) ? "/BT" : "",
             (chip_info.features & CHIP_FEATURE_BLE) ? "/BLE" : "",
             chip_info.revision);
}
