cmake_minimum_required(VERSION 3.5)

# --- DANH SÁCH LOẠI BỎ (EXCLUDE LIST) ---
set(EXCLUDE_COMPONENTS 
    # 1. Driver màn hình mặc định của IDF (Đã có LovyanGFX thay thế)
    esp_lcd             
    esp_lcd_touch       # Nếu bạn dùng cảm ứng qua LovyanGFX thì cũng không cần cái này

    # 2. Các giao thức Mạng & Wi-Fi (Không dùng)
    esp_wifi
    esp_eth
    wpa_supplicant
    esp_netif
    esp_http_client
    esp_http_server
    esp_https_ota
    esp_https_server
    mqtt
    protocomm
    wifi_provisioning
    mdns
    coap
    asio
    jsmn
    libsodium
    
    # 3. Unit Test
    unity
    cmock
)

# Lưu ý: 
# - Giữ lại 'bt' (Bluetooth) vì bạn dùng BLE.
# - Giữ lại 'driver' (GPIO, RMT, I2C...) cho Step Motor và Encoder.
# - Giữ lại 'freemodbus' (nếu bạn dùng thư viện Modbus có sẵn của IDF).

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(TEST-ESP32S3-PSRAM)