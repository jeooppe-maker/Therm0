#pragma once

#include "wifi_manager.h"


typedef enum{
    WIFI_STATE_IDLE,
    WIFI_STATE_CONNECTING,
    WIFI_STATE_CONNECTED,
    WIFI_STATE_DISCONNECTED
} wifi_state_t;

void wifi_start_connection(void);
void notify_callbacks(wifi_manager_event_t event);


extern wifi_state_t s_state;
extern bool s_connected;
extern int s_retry_count;