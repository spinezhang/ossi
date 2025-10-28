#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <assert.h>
#include <stdbool.h>

#include "queue_ssi.h"
#include "thread_ssi.h"
#include "memory_ssi.h"
#include "mutex_ssi.h"
#include "time_ssi.h"

#ifdef __LINUX__
#define SEND_THREAD_COUNT 100
#define MSGS_PER_THREAD   100
#else
#define SEND_THREAD_COUNT 20
#define MSGS_PER_THREAD 20
#endif

typedef struct {
    int         index;
    uintptr_t   threadId;
    uint32_t    startTick;
} MsgInfo;

int recvMsgCount = 0;
QueueId testQueue;

void recvThreadEntry(void *arg) {
    (void)arg;
    while(true) {
        MsgInfo msg;
        QueueReceive(testQueue, &msg, WAIT_FOREVER);
        uint32_t currentTick = GetTimeMilliseconds();
        int gap = currentTick - msg.startTick;
        // assert(gap < 100);
	    printf("receive message index:%d, threadId:%u, start:%u, gap:%d\n", msg.index, msg.threadId, msg.startTick, gap);
        recvMsgCount++;
    }
}

void sendThreadEntry(void *arg) {
    for (int i = 0; i < MSGS_PER_THREAD; i++) {
        MsgInfo msg;
        msg.index = i;
        msg.threadId = (uintptr_t)arg;
        msg.startTick = GetTimeMilliseconds();
	    printf("thread:%u send msg:%d, start:%u\n", msg.threadId, msg.index, msg.startTick);
        QueueSend(testQueue, &msg, WAIT_FOREVER);
        ThreadSleep(rand() & 0xff);
    }
}

int main() {
	#ifdef __FREERTOS__
	extern void BoardInit(void);
	BoardInit();
	#endif

    srand(time(NULL));
    testQueue = QueueCreate(SEND_THREAD_COUNT * MSGS_PER_THREAD, sizeof(MsgInfo));

    (void)ThreadCreate("recvThread", recvThreadEntry, 0, 7, NULL);

    for (int i = 0; i < SEND_THREAD_COUNT; ++i) {
        (void)ThreadCreate("sendThread", sendThreadEntry, 0, 8, (void *)(intptr_t)i);
    }

    #ifdef __FREERTOS__
	OsKernelStart();
	exit(1);
    #else
    ThreadSleep(100);
    while (recvMsgCount < SEND_THREAD_COUNT*MSGS_PER_THREAD) {
        ThreadSleep(100);
    }

    QueueDestroy(testQueue);
    #endif

    return 0;
}
