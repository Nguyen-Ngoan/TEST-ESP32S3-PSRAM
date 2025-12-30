# # The following five lines of boilerplate have to be in your project's
# # CMakeLists in this exact order for cmake to work correctly
# cmake_minimum_required(VERSION 3.16)

# include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# project(TEST-ESP32S3-PSRAM)

cmake_minimum_required(VERSION 3.5)

# --- THÊM DÒNG NÀY VÀO TRƯỚC DÒNG include(...) ---
set(EXCLUDE_COMPONENTS esp_lcd)
# -------------------------------------------------

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(TEST-ESP32S3-PSRAM)