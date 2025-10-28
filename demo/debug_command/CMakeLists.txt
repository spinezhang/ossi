cmake_minimum_required(VERSION 3.20.0)

if(NOT DEFINED ENV{ZEPHYR_BASE})
    clear_var()
    set(MODULE_INCLUDE_DIRS ${CMAKE_CURRENT_LIST_DIR}/../../include)
    set(MODULE_SRCS
        debug_command_demo.c
        debug_commands_define.c
        demo_module1.c
        demo_module2.c
    )    
    set(MODULE_STATIC_LIBS
        ossi
    )
    if("${CMAKE_PRESET_NAME}" STREQUAL "arm-eabi-debug")
    list(APPEND MODULE_SRCS ${BOARD_SRCS})
    list(APPEND MODULE_STATIC_LIBS freertos)
    set(MODULE_LINK_SCRIPT ${BOARD_LINK_SCRIPT})
    endif()
    add_app(debug_command_demo)
else()
    set(EXTRA_ZEPHYR_MODULES 
        "${CMAKE_CURRENT_LIST_DIR}/../..")
    find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

    project(debug_command_demo)

    target_sources(app PRIVATE 
        debug_command_demo.c
        debug_commands_define.c
        demo_module1.c
        demo_module2.c
    )
    target_include_directories(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../../include)
endif()