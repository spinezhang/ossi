#include "debug_command.h"

extern void debugCommand300(uint8_t *data, uint16_t len);
extern void debugCommand400(uint8_t *data, uint16_t len);

DEBUG_COMMAND_REGISTER(300, debugCommand300, "Test Command 300");

DEBUG_COMMAND_REGISTER(400, debugCommand400, "Test Command 400");
