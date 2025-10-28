#include "debug_command.h"
#include <stdio.h>

DEBUG_COMMAND(200, "Test Command 200") {
    (void)data;
    (void)len;
    printf("Test Command module 2 200 received\n");
}

void debugCommand400(uint8_t *data, uint16_t len) {
    (void)data;
    (void)len;
    printf("Test Command module 2 400 received\n");
}
