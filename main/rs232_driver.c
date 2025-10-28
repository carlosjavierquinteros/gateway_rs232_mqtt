#include "rs232_driver.h"
#include "esp_log.h"
#include "driver/uart.h"

static const char *TAG = "RS232";

void rs232_init(void)
{
    // Aquí configurás UART con los pines que uses y niveles TTL.
    // Si usas MAX3232, TX/RX del MAX3232 van a pines UART del ESP32-S3.
    uart_config_t uart_config = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };
    // Ajustá UART_NUM_1 y pines RXD/TXD a tus conexiones
    uart_param_config(UART_NUM_1, &uart_config);
    uart_driver_install(UART_NUM_1, 2048, 0, 0, NULL, 0);
    ESP_LOGI(TAG, "RS232 (UART1) inicializado (stub)");
}

int rs232_read_line(char *buf, int buf_len)
{
    // stub: leer hasta newline o retornar 0 si no hay datos
    int len = uart_read_bytes(UART_NUM_1, (uint8_t*)buf, buf_len - 1, 50 / portTICK_RATE_MS);
    if (len > 0) {
        buf[len] = 0;
        return len;
    }
    return 0;
}

void rs232_write(const char *buf)
{
    uart_write_bytes(UART_NUM_1, buf, strlen(buf));
}
