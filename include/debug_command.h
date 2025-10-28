#ifndef DEBUG_COMMAND_H
#define DEBUG_COMMAND_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#ifndef MAX_DEBUG_COMMANDS
    #define MAX_DEBUG_COMMANDS 50
#endif

#define DEBUG_COMMAND_REGISTER(id, handler, description) \
    __attribute__((constructor)) static void register_##id##_command(void) { \
        DebugCommandRegister(id, handler, description); \
    }

#define DEBUG_COMMAND(id, description) \
    static void debug_##id##_handler(uint8_t *data, uint16_t len); \
    __attribute__((constructor)) static void register_##id##_command(void) { \
        DebugCommandRegister(id, debug_##id##_handler, description); \
    } \
    static void debug_##id##_handler(uint8_t *data, uint16_t len)

typedef int (*DebugDataRecvCallback)(uint8_t *buffer, uint16_t bufferLen);
typedef void (*DebugCommandHandler)(uint8_t *data, uint16_t len);

void DebugCommandTaskInit(DebugDataRecvCallback func);
int DebugCommandRegister(uint32_t command_id, DebugCommandHandler handler, const char *description);

#ifdef __cplusplus
}
#endif

#endif // DEBUG_COMMAND_H
