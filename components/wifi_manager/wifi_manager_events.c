#include "wifi_manager_internal.h"
#include "wifi_manager.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define WIFI_MAX_RETRY 5
#define WIFI_RETRY_DELAY_MS 5000

static const char *TAG = "wifi_manager_events";

typedef struct {
    wifi_manager_callback_t callback;
    void *args;
} callback_entry_t;

#define MAX_CALLBACKS 5
static callback_entry_t s_callbacks[MAX_CALLBACKS];
static int s_callback_count = 0;



esp_err_t wifi_manager_events_register_callback(wifi_manager_callback_t callback, void *args)
{
    if (s_callback_count >= MAX_CALLBACKS) {
        return ESP_ERR_INVALID_STATE;
    }
    s_callbacks[s_callback_count].callback = callback;
    s_callbacks[s_callback_count].args = args;
    s_callback_count++;
    return ESP_OK;
}

void notify_callbacks(wifi_manager_event_t event)
{
    for (int i = 0; i < s_callback_count; i++) {
        s_callbacks[i].callback(event, s_callbacks[i].args);
    }
}

void wifi_event_handler(void *event_handler_arg, esp_event_base_t event_base, int32_t event_id, void *event_data) {
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        s_connected = false;
        s_state = WIFI_STATE_DISCONNECTED;
        notify_callbacks(WIFI_EVENT_DISCONNECTED);

        if (s_retry_count < WIFI_MAX_RETRY) {
            s_retry_count++;
            vTaskDelay(pdMS_TO_TICKS(WIFI_RETRY_DELAY_MS));
            s_state = WIFI_STATE_CONNECTING;
            wifi_start_connection();
        }
        else {
            notify_callbacks(WIFI_EVENT_FAILED);
        }
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        s_connected = true;
        s_state = WIFI_STATE_CONNECTED;
        s_retry_count = 0;
        notify_callbacks(WIFI_EVENT_CONNECTED);
    }
    // switch (event_id) {
    //     case WIFI_EVENT_STA_DISCONNECTED:
    //         s_connected = false;
    //         s_state = WIFI_STATE_DISCONNECTED;
    //         notify_callbacks(WIFI_EVENT_DISCONNECTED);
    //         break;
    //     case IP_EVENT_STA_GOT_IP:
    //         notify_callbacks(WIFI_EVENT_CONNECTED);
    //         break;
    //     default:
    //         break;
    // }
}

void wifi_manager_events_init(void)
{
    ESP_LOGI(TAG, "Initializing wifi manager events");
    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL);
    esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL);
}