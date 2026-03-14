idf_component_register(
    SRCS 
        "wifi_manager.c"
        "wifi_manager_storage.c"
        "wifi_manager_events.c"
    INCLUDE_DIRS "include"
    REQUIRES 
        esp_wifi    # Wi-Fi driver
        nvs_flash   # Storage
        esp_event   # Event loop
)