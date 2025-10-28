set(CMAKE_CXX_STANDARD 11)

if(CONFIG_ZEPHYR_OSSI_MODULE)
  set(TARGET_OS "zephyr")

  set(OSSI_DIR ${ZEPHYR_CURRENT_MODULE_DIR})
  zephyr_library()
  zephyr_library_sources(
    ${OSSI_DIR}/src/bilist.c
    ${OSSI_DIR}/src/multi_timer.c
    ${OSSI_DIR}/src/log.c
    ${OSSI_DIR}/src/serial_transmission.c
    ${OSSI_DIR}/src/ring_buffer.c
    ${OSSI_DIR}/src/debug_command.c
    ${OSSI_DIR}/src/${TARGET_OS}/event_ssi.c
    ${OSSI_DIR}/src/${TARGET_OS}/memory_ssi.c
    ${OSSI_DIR}/src/${TARGET_OS}/mutex_ssi.c
    ${OSSI_DIR}/src/${TARGET_OS}/thread_ssi.c
    ${OSSI_DIR}/src/${TARGET_OS}/time_ssi.c
    ${OSSI_DIR}/src/${TARGET_OS}/semaphore_ssi.c
    ${OSSI_DIR}/src/${TARGET_OS}/queue_ssi.c
  )

  zephyr_include_directories(${OSSI_DIR}/include)

  zephyr_compile_definitions(
    __ZEPHYR__
  )

endif()
