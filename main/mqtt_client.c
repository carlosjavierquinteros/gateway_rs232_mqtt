#include <stdio.h>
#include <string.h>
#include "mqtt_client.h"
#include "esp_log.h"
#include "sensor_sim.h"

// Cambia esto por la IP de tu PC Broker Mosquitto en la misma red.
// Ej: "mqtt://192.168.1.50:1883"
#ifndef BROKER_URI
#define BROKER_URI "mqtt://192.168.0.129:1883"
#endif

static const char *TAG = "MQTT";
esp_mqtt_client_handle_t client;

void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;
    switch (event->event_id) {
        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "MQTT conectado");
            break;
        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGW(TAG, "MQTT desconectado");
            break;
        case MQTT_EVENT_PUBLISHED:
            ESP_LOGD(TAG, "Mensaje publicado, id=%d", event->msg_id);
            break;
        default:
            break;
    }
}

void mqtt_app_start(void)
{
    esp_mqtt_client_config_t mqtt_cfg = {
        .uri = BROKER_URI
    };

    ESP_LOGI(TAG, "Inicializando MQTT, broker: %s", BROKER_URI);
    client = esp_mqtt_client_init(&mqtt_cfg);
    if (client == NULL) {
        ESP_LOGE(TAG, "esp_mqtt_client_init fallo");
        return;
    }

    esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(client);
}

void mqtt_publish_sensor_data(sensor_data_t data)
{
    char payload[128];
    int len = snprintf(payload, sizeof(payload), "{\"timestamp\":%lu,\"temperatura\":%.2f,\"presion\":%.3f}",
                       data.timestamp, data.temperatura, data.presion);
    if (len < 0) {
        ESP_LOGE(TAG, "Error formateando payload");
        return;
    }

    int msg_id = esp_mqtt_client_publish(client,
                                         "factory/linea1/sensores",
                                         payload,
                                         0,
                                         1,
                                         0);
    if (msg_id < 0) {
        ESP_LOGW(TAG, "Fallo publicar mqtt");
    } else {
        ESP_LOGD(TAG, "Publicado id=%d payload=%s", msg_id, payload);
    }
}
