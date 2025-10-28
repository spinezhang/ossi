#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "thread_ssi.h"
#include "debug_command.h"


int testDebugRecv(uint8_t *data, uint16_t bufferLen) {
    (void)bufferLen;
    static int testCount = 0 ;
    if (testCount >= 4) {
        return 0;
    }
    uint32_t commandId;

    if (testCount == 0) {
        commandId = 100;
    } else if (testCount == 1) {
        commandId = 200;
    } else if (testCount == 2) {
        commandId = 300;
    } else if (testCount == 3) {
        commandId = 400;
    }   
    memcpy(data, &commandId, sizeof(uint32_t));
    testCount ++;
    return sizeof(uint32_t);
}

int main() {
	#ifdef __FREERTOS__
	extern void BoardInit(void);
	BoardInit();
	#endif

    DebugCommandTaskInit(testDebugRecv);

    #ifdef __FREERTOS__
	OsKernelStart();
	exit(1);
    #endif

    return 0;
}
