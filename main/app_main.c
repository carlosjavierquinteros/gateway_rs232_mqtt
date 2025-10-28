#include <stdio.h>
#include "driver_uart.h"
#include "service_mqtt.h"
#include "service_rs232.h"
#include "core/logs.h"

void app_main(void)
{
    log_info("Sistema Gateway RS232-MQTT iniciado");

    // Inicialización de módulos
    uart_driver_init();
    mqtt_service_init();
    rs232_service_init();

    log_info("Sistema inicializado correctamente");
}
