#pragma once
#include "esp_err.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum{
    WIFI_EVENT_CONNECTED,
    WIFI_EVENT_DISCONNECTED,
    WIFI_EVENT_FAILED
} wifi_manager_event_t;

typedef void (*wifi_manager_callback_t)(wifi_manager_event_t event, void *args);

esp_err_t wifi_manager_init(void);
esp_err_t wifi_manager_start(void);
esp_err_t wifi_manager_stop(void);

esp_err_t wifi_manager_set_credentials(const char *ssid, const char *password);
bool wifi_manager_is_connected(void);
esp_err_t wifi_manager_register_callback(wifi_manager_callback_t callback, void *args);

#ifdef __cplusplus
}
#endif