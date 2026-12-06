cmake_minimum_required(VERSION 3.18.0)

#set(ZEPHYR_EXTRA_MODULES "${CMAKE_CURRENT_SOURCE_DIR}/module")
set(DTC_OVERLAY_FILE "${CMAKE_CURRENT_SOURCE_DIR}/boards/mycustom/esp32s3_bms/esp32s3_bms_procpu.overlay")
list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(wahu_bms)
target_sources(app PRIVATE src/main.c)
