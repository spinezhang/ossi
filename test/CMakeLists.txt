cmake_minimum_required(VERSION 3.20.0)

set(EXTRA_ZEPHYR_MODULES 
    "${CMAKE_CURRENT_LIST_DIR}/.."
    "${CMAKE_CURRENT_LIST_DIR}/../../Unity")
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(ossi_unittest)

target_sources(app PRIVATE test_timer.c test_ring_buffer.c)
target_include_directories(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../include)
