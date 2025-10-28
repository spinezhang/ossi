#include "debug_command.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "thread_ssi.h"

#define DEBUG_DATA_LEN 64

typedef struct {
    uint32_t commandId;
    DebugCommandHandler handler;
    const char *description;
} DebugCommand;

static DebugCommand debugCommands[MAX_DEBUG_COMMANDS];
static int commandCount = -1;

static void debugCommandProcess(uint8_t *data, uint16_t len) {
    if (len < sizeof(uint32_t)) {
        return; // Invalid data
    }

    uint32_t commandId;
    memcpy(&commandId, data, sizeof(uint32_t));

    for (uint8_t i = 0; i < commandCount; i++) {
        if (debugCommands[i].commandId == commandId) {
            if (debugCommands[i].handler != NULL) {
                debugCommands[i].handler(data + sizeof(uint32_t), len - sizeof(uint32_t));
            }
            return;
        }
    }
}

static void debugCommandThreadEntry(void *arg) {
    DebugDataRecvCallback recvFunc = (DebugDataRecvCallback)arg;
    uint8_t data[DEBUG_DATA_LEN];

    while (1) {
        int len = recvFunc(data, DEBUG_DATA_LEN);
        if (len == 0) {
            continue;
        }

		debugCommandProcess(data, len);
	}
}

static void debugCommandInit(void) {
    if (commandCount < 0) {
        memset(debugCommands, 0, sizeof(debugCommands));
        commandCount = 0;
    }
}

void DebugCommandTaskInit(DebugDataRecvCallback func) {
    assert(func != NULL);

	(void)ThreadCreate("DebugThread", debugCommandThreadEntry, 0, 7, func);
}

int DebugCommandRegister(uint32_t commandId, DebugCommandHandler handler, const char *description) {
    if (commandCount < 0) {
        debugCommandInit();
    }

    if (commandCount >= MAX_DEBUG_COMMANDS) {
        return -1; // No more space for debugCommands
    }

    for (uint8_t i = 0; i < commandCount; i++) {
        if (debugCommands[i].commandId == commandId) {
            return -2; // Command already registered
        }
    }

    debugCommands[commandCount].commandId = commandId;
    debugCommands[commandCount].handler = handler;
    debugCommands[commandCount].description = description;
    commandCount++;

    return 0;
}
