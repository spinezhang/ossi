cmake_minimum_required(VERSION 3.20)
project(ossi)

if(NOT DEFINED ENV{ZEPHYR_BASE})

if(NOT "${CMAKE_PRESET_NAME}" STREQUAL "linux-debug" AND "${QEMU_DEMO}" STREQUAL "YES")
    include (freertos_cortex_m3_qemu/qemu_board.cmake)
endif()

include(cmake/template.cmake)

if(NOT "${CMAKE_PRESET_NAME}" STREQUAL "linux-debug")
    add_build_directory(
        ../freertos
    )
    set(MODULE_INCLUDE_DIRS
        ${BOARD_INC_DIRS}
        "${FREERTOS_DIR}/include"
    )
endif()

set(MODULE_SRCS
    ${CMAKE_CURRENT_LIST_DIR}/src/bilist.c
    ${CMAKE_CURRENT_LIST_DIR}/src/multi_timer.c
    ${CMAKE_CURRENT_LIST_DIR}/src/log.c
    ${CMAKE_CURRENT_LIST_DIR}/src/ring_buffer.c
    ${CMAKE_CURRENT_LIST_DIR}/src/serial_transmission.c
    ${CMAKE_CURRENT_LIST_DIR}/src/debug_command.c
    ${CMAKE_CURRENT_LIST_DIR}/src/safe_string.c
    ${CMAKE_CURRENT_LIST_DIR}/src/${TARGET_OS}/event_ssi.c
    ${CMAKE_CURRENT_LIST_DIR}/src/${TARGET_OS}/mutex_ssi.c
    ${CMAKE_CURRENT_LIST_DIR}/src/${TARGET_OS}/thread_ssi.c
    ${CMAKE_CURRENT_LIST_DIR}/src/${TARGET_OS}/time_ssi.c
    ${CMAKE_CURRENT_LIST_DIR}/src/${TARGET_OS}/semaphore_ssi.c
    ${CMAKE_CURRENT_LIST_DIR}/src/${TARGET_OS}/queue_ssi.c
)

if( "${OVERWROTE_CPP_NEW}" STREQUAL "YES")
    list(APPEND MODULE_SRCS  ${CMAKE_CURRENT_LIST_DIR}/src/EmbeddedNew.cpp)
endif()

if (NOT "${TARGET_OS}" STREQUAL "freertos")
    list(APPEND MODULE_SRCS ${CMAKE_CURRENT_LIST_DIR}/src/${TARGET_OS}/memory_ssi.c)
endif()

add_static_lib(${PROJECT_NAME})

if(("${CMAKE_PRESET_NAME}" STREQUAL "linux-debug") OR ("${CMAKE_PRESET_NAME}" STREQUAL "arm-eabi-debug" AND "${QEMU_DEMO}" STREQUAL "YES"))

add_subdirectory(demo/bilist)
add_subdirectory(demo/queue)
add_subdirectory(demo/timer)
add_subdirectory(demo/debug_command)
endif() # if(("${CMAKE_PRESET_NAME}" STREQUAL "linux-debug") OR ("${CMAKE_PRESET_NAME}" STREQUAL "arm-eabi-debug" AND "${QEMU_DEMO}" STREQUAL "YES"))

else()
    if ("${BILIST_DEMO}" STREQUAL "YES")
        add_subdirectory(demo/bilist)
    elseif("${QUEUE_DEMO}" STREQUAL "YES")
        add_subdirectory(demo/queue)
    elseif("${TIMER_DEMO}" STREQUAL "YES")
        add_subdirectory(demo/timer)
    elseif("${DEBUG_COMMAND_DEMO}" STREQUAL "YES")
        add_subdirectory(demo/debug_command)
    else()
        add_subdirectory(test)
    endif()
endif()  # if(NOT DEFINED ENV{ZEPHYR_BASE})
