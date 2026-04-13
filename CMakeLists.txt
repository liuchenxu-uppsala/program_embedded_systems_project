cmake_minimum_required(VERSION 3.20)
list(APPEND ZEPHYR_EXTRA_MODULES ${CMAKE_CURRENT_SOURCE_DIR}/drivers)
list(APPEND DTS_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/drivers/sensor/ss49e)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(anti_bike_theft_project)


target_sources(app PRIVATE src/main.c)
