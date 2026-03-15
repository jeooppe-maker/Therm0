#include "nvs_manager.h"

esp_err_t nvs_manager_init_partition(const char *partition_name) {
    return nvs_flash_init_partition(partition_name);
}

esp_err_t nvs_manager_init(void) {
    return nvs_flash_init();
}
