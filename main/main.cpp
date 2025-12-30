#include <stdio.h>
#include "esp_system.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "led_strip.h" 

static const char *TAG = "PSRAM_CHECK";

// --- CẤU HÌNH LED RGB ---
#define BLINK_GPIO 48
// Chu kỳ đổi màu: 800ms (đơn vị micro giây cho esp_timer)
#define BLINK_PERIOD_US 800000 

// Biến toàn cục quản lý LED
static led_strip_handle_t led_strip;

// Hàm khởi tạo LED RGB (Sử dụng RMT backend)
void configure_led(void) {
    ESP_LOGI(TAG, "Configuring RGB LED on GPIO %d...", BLINK_GPIO);
    
    led_strip_config_t strip_config = {
        .strip_gpio_num = BLINK_GPIO,
        .max_leds = 1, // Board chỉ có 1 bóng LED onboard
        .led_model = LED_MODEL_WS2812, // Model phổ biến nhất trên S3 DevKit
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
        .flags = {
            .invert_out = false,
        }
    };

    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = 10 * 1000 * 1000, // 10MHz
        .flags = {
            .with_dma = false, // 1 LED thì không cần DMA
        }
    };

    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    // Tắt LED lúc khởi động
    led_strip_clear(led_strip);
}

// Hàm đổi màu LED (Non-blocking logic sẽ gọi hàm này)
void blink_led(void) {
    static int s_led_state = 0;
    
    // Máy trạng thái màu sắc: Đỏ -> Xanh Lá -> Xanh Dương -> Tắt
    switch (s_led_state) {
        case 0:
            // Màu Đỏ (Red, Green, Blue) - Độ sáng thấp (20) cho đỡ chói
            led_strip_set_pixel(led_strip, 0, 20, 0, 0); 
            ESP_LOGI(TAG, "LED Color: RED");
            break;
        case 1:
            // Màu Xanh Lá
            led_strip_set_pixel(led_strip, 0, 0, 20, 0);
            ESP_LOGI(TAG, "LED Color: GREEN");
            break;
        case 2:
            // Màu Xanh Dương
            led_strip_set_pixel(led_strip, 0, 0, 0, 20);
            ESP_LOGI(TAG, "LED Color: BLUE");
            break;
        case 3:
            // Tắt
            led_strip_clear(led_strip);
            ESP_LOGI(TAG, "LED Color: OFF");
            break;
    }
    
    // Gửi dữ liệu ra LED
    led_strip_refresh(led_strip);

    // Chuyển trạng thái tiếp theo, quay vòng 0-3
    s_led_state++;
    if (s_led_state > 3) {
        s_led_state = 0;
    }
}

extern "C" void app_main(void) {
    // --- PHẦN CODE CŨ CỦA BẠN (GIỮ NGUYÊN) ---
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
    // --- HẾT PHẦN CODE CŨ ---

    // --- PHẦN MỚI: Khởi tạo LED ---
    configure_led();

    // Biến lưu thời gian lần cuối cập nhật LED
    int64_t last_time = esp_timer_get_time();

    while (1) {
        // --- LOGIC NON-BLOCKING CHO LED ---
        int64_t current_time = esp_timer_get_time();
        
        // Kiểm tra nếu đã trôi qua 800ms (800.000 micro giây)
        if ((current_time - last_time) >= BLINK_PERIOD_US) {
            blink_led();            // Đổi màu
            last_time = current_time; // Cập nhật mốc thời gian
        }

        // Delay nhỏ để tránh Watchdog Trigger (nhường CPU cho các task khác)
        // Việc này không chặn logic LED vì ta kiểm tra thời gian thực (wall-clock time)
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}