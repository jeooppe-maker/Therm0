#pragma once

#include "esp_err.h"
#include <stddef.h>
#include <stbool.h>

esp_err_t nvs_manager_init_partition(const char *partition_name);
esp_err_t nvs_manager_init(void);

esp_err_t nvs_manager_init_partitions(const char **partitions, size_t count);
esp_err_t nvs_manager_init_all_partitions(void);