
#ifndef LOGS_H
#define LOGS_H

#include "esp_log.h"

#define LOG_TAG_MAIN "MAIN"
#define LOG_TAG_UART "UART"
#define LOG_TAG_RS232 "RS232"
#define LOG_TAG_MQTT "MQTT"

void log_system_info(void);

#endif
