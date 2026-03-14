#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "wifi_manager.h"
#include <stdio.h>


void wifi_task(void *pvParameters) {
    wifi_manager_start();
    while (1) {
        if (wifi_manager_is_connected()) {
            printf("Connected to WiFi\n");
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    wifi_manager_init();
    xTaskCreate(wifi_task, "wifi_task", 4096, NULL, 5, NULL);

} 