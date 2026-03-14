#include "esp_log.h"
#include "nvs_flash.h"
#include "nvs.h"
#include <string.h>
#include "wifi_manager_storage.h"


static const char *TAG = "wifi_manager_storage";

#define NVS_NAMESPACE "wifi_manager"
#define NVS_KEY_SSID "ssid"
#define NVS_KEY_PASSWORD "password"

void wifi_manager_storage_init(void)
{
    ESP_LOGI(TAG, "Initializing wifi manager storage");
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        err = nvs_flash_init();
    }
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize NVS");
        return;
    }
}

esp_err_t wifi_manager_storage_set_credentials(const char *ssid, const char *password)
{
    nvs_handle handle;
    esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to open NVS handle");
        return err;
    }
    err = nvs_set_str(handle, NVS_KEY_SSID, ssid);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to set NVS key");
        nvs_close(handle);
        return err;
    }
    err = nvs_set_str(handle, NVS_KEY_PASSWORD, password);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to set NVS key");
        nvs_close(handle);
        return err;
    }
    nvs_commit(handle);
    nvs_close(handle);
    return ESP_OK;
}

esp_err_t wifi_manager_storage_get_credentials(char *ssid, char *password)
{
    nvs_handle handle;
    esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to open NVS handle");
        return err;
    }
    size_t ssid_len = sizeof(ssid);
    size_t password_len = sizeof(password);
    err = nvs_get_str(handle, NVS_KEY_SSID, ssid, &ssid_len);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to get NVS key");
        nvs_close(handle);
        return err;
    }
    err = nvs_get_str(handle, NVS_KEY_PASSWORD, password, &password_len);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to get NVS key");
        nvs_close(handle);
        return err;
    }
    nvs_close(handle);
    return ESP_OK;
}