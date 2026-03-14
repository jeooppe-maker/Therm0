#pragma once

void wifi_manager_events_init(void);
esp_err_t wifi_manager_events_register_callback(wifi_manager_callback_t callback, void *args);

void notify_callbacks(wifi_manager_event_t event);
