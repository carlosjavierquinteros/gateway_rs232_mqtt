idf_component_register(
    SRCS "main.c" "wifi_manager.c" "mqtt_client.c" "sensor_sim.c" "datalogger.c" "rs232_driver.c"
    INCLUDE_DIRS "."
    REQUIRES esp_mqtt esp_spiffs
)

