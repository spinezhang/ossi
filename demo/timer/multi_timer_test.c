#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <assert.h>

#include "multi_timer.h"
#include "thread_ssi.h"
#include "time_ssi.h"
#include "memory_ssi.h"
#include "mutex_ssi.h"

#ifdef __LINUX__
#define THREAD_COUNT 100
#define TIMER_PER_THREAD   100
#else
#define THREAD_COUNT 10
#define TIMER_PER_THREAD   20
#endif
#define MAX_TIMER_LEN 5000

typedef struct {
    int         index;
    uint32_t    startTick;
    uint32_t    timeout;
} TimerTestInfo;

int timeoutCount = 0;
int timeStartCount = 0;
TimerTestInfo testInfo[THREAD_COUNT * TIMER_PER_THREAD];
MutexId lock;

static int timeroutCallback(TimerId timer, void *param) {
    uint32_t currentTick = GetTimeMilliseconds();
    TimerTestInfo *info = (TimerTestInfo *)param;
    
    int gap = currentTick - info->startTick - info->timeout;
    if (gap < 0)
        gap = -gap;
    // assert(gap < 200);
	printf("timer:0x%x(%d) triggered at:%u, start at:%lu, timeout:%lu, gap:%d\n", timer, info->index, currentTick, info->startTick, info->timeout, gap);

    timeoutCount++;
	return 0;
}

static void testTimerThread(void *arg) {
    for (int i = 0; i < TIMER_PER_THREAD; i++) {
        LOCK(&lock);
        int index = timeStartCount;
        TimerTestInfo *info = &testInfo[index];
        timeStartCount++;
        UNLOCK(&lock);
        unsigned int seed;
        ThreadSleep(rand_r(&seed) & 0x7f);
        uint32_t timeout = (rand_r(&seed) % (MAX_TIMER_LEN/100)) * 100;
        if (timeout == 0)
            timeout = 200 + i*100;

        info->index = index;
        info->timeout = timeout;

        TimerId timer = TimerCreate(timeroutCallback, (void *)info);
        uint32_t timerStartTick = GetTimeMilliseconds();
        info->startTick = timerStartTick;
        printf("timerThread(%ld), start timer at %u, timerout %d\n", (int64_t)arg, timerStartTick, timeout);
        TimerStart(timer, timeout, TIMER_STANDBY);
    }
}

static void testEntry(void *arg) {
    (void)arg;
    for (int i = 0; i < THREAD_COUNT; ++i) {
        (void)ThreadCreate("testTimerThread", testTimerThread, 0, 8, (void *)(intptr_t)i);
        unsigned int seed;
        ThreadSleep(rand_r(&seed) & 0xFF);
    }
}

int main() {
	#ifdef __FREERTOS__
	extern void BoardInit(void);
	BoardInit();
	#endif

    srand(time(NULL));
    TimerLibInit(TIMER_SRC_THREAD, 100, THREAD_COUNT);
    MutexInit(&lock);
	(void)ThreadCreate("testThread", testEntry, 0, 7, NULL);

    #ifdef __FREERTOS__
	OsKernelStart();
	exit(1);
    #else
    ThreadSleep(1000);
    while (timeoutCount < THREAD_COUNT*TIMER_PER_THREAD) {
        ThreadSleep(100);
    }

    TimerLibDestroy();
    MutexDestroy(&lock);
    #endif
    
    return 0;
}
