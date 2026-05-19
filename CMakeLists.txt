cmake_minimum_required(VERSION 3.20.0)

set(BOARD rpi_pico2/rp2350a/m33)

list(APPEND ZEPHYR_EXTRA_MODULES
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/ss49e
)

find_package(Zephyr)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(OPENOCD "openocd")
set(OPENOCD_DEFAULT_PATH "/usr/local/share/openocd/scripts")

project(anti_bike_theft_project)

target_include_directories(app PRIVATE src/inc)
target_sources(app PRIVATE src/main.c)