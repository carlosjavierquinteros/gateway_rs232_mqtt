idf_component_register(
    SRCS "app_main.c" "main.c"
    INCLUDE_DIRS "."
    REQUIRES esp_mqtt esp_spiffs
)

