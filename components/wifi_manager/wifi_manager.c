#include "wifi_manager.h"
#include "wifi_manager_storage.h"
#include "wifi_manager_internal.h"
#include "wifi_manager_events.h"
#include "esp_log.h"
#include "esp_wifi.h"


static const char *TAG = "wifi_manager";

wifi_state_t s_state = WIFI_STATE_IDLE;
bool s_connected = false;
int s_retry_count = 0;

static char s_ssid[32];
static char s_password[64];

esp_err_t wifi_manager_init(void)
{
    ESP_LOGI(TAG, "Initializing wifi manager");
    return ESP_OK;
}

void wifi_start_connection(void) {
    if(strlen(s_ssid) == 0) {
        ESP_LOGW(TAG, "No SSID set, cannot connect");
        s_state = WIFI_STATE_DISCONNECTED;
        notify_callbacks(WIFI_EVENT_FAILED);
        return;
    }
    wifi_config_t wifi_config = {
        .sta = {
            .ssid = "",
            .password = "",
        },
    };
    strncpy((char *)wifi_config.sta.ssid, s_ssid, sizeof(wifi_config.sta.ssid)-1);
    strncpy((char *)wifi_config.sta.password, s_password, sizeof(wifi_config.sta.password)-1);
    
    ESP_ERROR_CHECK(esp_wifi_set_config(ESP_IF_WIFI_STA, &wifi_config));
    ESP_LOGI(TAG, "Connecting to %s", s_ssid);
    ESP_ERROR_CHECK(esp_wifi_connect());
}
esp_err_t wifi_manager_start(void)
{
    ESP_LOGI(TAG, "Starting wifi manager");
    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_start();

    s_state = WIFI_STATE_CONNECTING;
    wifi_start_connection();
    return ESP_OK;
}


esp_err_t wifi_manager_stop(void)
{
    ESP_LOGI(TAG, "Stopping wifi manager");
    s_state = WIFI_STATE_IDLE;
    s_connected = false;
    return esp_wifi_stop();
}

bool wifi_manager_is_connected(void)
{
    return s_connected;
}

esp_err_t wifi_manager_register_callback(wifi_manager_callback_t callback, void *args)
{
    return wifi_manager_events_register_callback(callback, args);
}

esp_err_t wifi_manager_set_credentials(const char *ssid, const char *password)
{
    return wifi_manager_storage_set_credentials(ssid, password);
}