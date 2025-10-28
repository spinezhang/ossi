#include "debug_command.h"
#include <stdio.h>

DEBUG_COMMAND(100, "Test Command 100") {
    (void)data;
    (void)len;
    printf("Test Command module 1100 received\n");
}

void debugCommand300(uint8_t *data, uint16_t len) {
    (void)data;
    (void)len;
    printf("Test Command module 1 300 received\n");
}

