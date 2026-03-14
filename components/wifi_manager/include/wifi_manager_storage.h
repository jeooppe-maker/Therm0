#pragma once


void wifi_manager_storage_init(void);
esp_err_t wifi_manager_storage_set_credentials(const char *ssid, const char *password);
esp_err_t wifi_manager_storage_get_credentials(char *ssid, char *password);