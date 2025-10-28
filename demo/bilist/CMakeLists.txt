# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

if(NOT DEFINED ENV{ZEPHYR_BASE})
    clear_var()
    set(MODULE_INCLUDE_DIRS ${CMAKE_CURRENT_LIST_DIR}/../../include)
    set(MODULE_SRCS
        multi_threads_bilist_test.c
    )    
    set(MODULE_STATIC_LIBS
        ossi
    )
    if("${CMAKE_PRESET_NAME}" STREQUAL "arm-eabi-debug")
    list(APPEND MODULE_SRCS ${BOARD_SRCS})
    list(APPEND MODULE_STATIC_LIBS freertos)
    set(MODULE_LINK_SCRIPT ${BOARD_LINK_SCRIPT})
    endif()

    add_app(bilist_pressure_test)
else()
    set(EXTRA_ZEPHYR_MODULES 
        "${CMAKE_CURRENT_LIST_DIR}/../..")
    find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

    project(ossi_bilist_demo)

    target_sources(app PRIVATE multi_threads_bilist_test.c)
    target_include_directories(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../../include)
endif()