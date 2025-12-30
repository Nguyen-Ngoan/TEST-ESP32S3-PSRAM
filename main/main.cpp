#include <stdio.h>
#include "esp_system.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"

static const char *TAG = "PSRAM_CHECK";

extern "C" void app_main(void) {
    printf("Check PSRAM...\n");

    // Lấy dung lượng PSRAM còn trống
    size_t free_psram = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
    
    // Lấy tổng dung lượng PSRAM
    size_t total_psram = heap_caps_get_total_size(MALLOC_CAP_SPIRAM);

    ESP_LOGI(TAG, "Total PSRAM: %d bytes (%d MB)", total_psram, total_psram / 1024 / 1024);
    ESP_LOGI(TAG, "Free PSRAM:  %d bytes", free_psram);

    if (total_psram > 0) {
        ESP_LOGI(TAG, "PSRAM init SUCCESS! (Octal Mode OK)");
        
        // Thử cấp phát 1MB
        void* ptr = heap_caps_malloc(1024 * 1024, MALLOC_CAP_SPIRAM);
        if (ptr) {
            ESP_LOGI(TAG, "Allocated 1MB successfully");
            free(ptr);
        } else {
            ESP_LOGE(TAG, "Failed to allocate memory");
        }
    } else {
        ESP_LOGE(TAG, "PSRAM not found! Check menuconfig (Octal Mode).");
    }

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}