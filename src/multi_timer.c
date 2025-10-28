#include "multi_timer.h"
#include <assert.h>
#include <string.h>
#include <stdbool.h>

#include "bilist.h"
#include "thread_ssi.h"
#include "mutex_ssi.h"
#include "event_ssi.h"
#include "memory_ssi.h"

enum {
    TIMER_SRC_EVENT = 1,
    TIMER_START_EVENT = 2,
    TIMER_STOP_EVENT = 4,
    TIMER_DESTRUCT_EVENT = 8,
} TIMER_EVENTS;

#define TIMER_EVENTS  (TIMER_SRC_EVENT | TIMER_START_EVENT | TIMER_STOP_EVENT | TIMER_DESTRUCT_EVENT)

typedef struct {
    BiNode node;

    TimerType type;
    TimerState state;
    uint32_t timerLen;
    uint32_t expire;
    TimerFunc func;
    void *userData;
    uint32_t index;
} TimerObject;

struct TimerLib {
    MutexId timerLock;
    uint32_t timerTicks;
    BiList  activeTimers;
    BiList  idelTimers;
    ThreadId timerTask;
    ThreadId srcTask;
    bool   timerExit;
    bool   timerSrcRunning;
    EventId event;
} timerLibContext;

static bool timerLibReady = false;
static uint32_t baseIntervalMilliseconds = 0;

static void releaseTimerLib() {
    MutexDestroy(&timerLibContext.timerLock);
    EventDestroy(timerLibContext.event);
    BiListDestroy(&timerLibContext.activeTimers);
    BiListDestroy(&timerLibContext.idelTimers);
    timerLibReady = false;
}

static void activeTimer(TimerObject *timer) {
    timer->expire = timerLibContext.timerTicks + timer->timerLen;
    timer->state = TIMER_ACTIVE;
    TimerObject *insertTo = (TimerObject *)BiListHead(&timerLibContext.activeTimers);
    if(insertTo == NULL) {
        BiListAppend(&timerLibContext.activeTimers, (BiNode *)timer);
    } else {
        while (insertTo != NULL) {
            if (insertTo->expire > timer->expire) {
                BiListInsert(&timerLibContext.activeTimers, (BiNode *)timer, (BiNode *)insertTo);
                return;
            }
            insertTo = (TimerObject *)BiNodeNext((BiNode *)insertTo);
        }
        BiListAppend(&timerLibContext.activeTimers, (BiNode *)timer);
    }
}

static void handleActiveTimer(TimerObject *timer) {
    if (timer->expire <= timerLibContext.timerTicks && timer->state == TIMER_ACTIVE) {
        int deleted = 0;
        if( timer->func != NULL) {
            deleted = (*timer->func)((TimerId)timer, timer->userData);
        }
        BiListRemoveNode(&timerLibContext.activeTimers, (BiNode *)timer);
        if ( !deleted && timer->type == TIMER_CYCLIC) {
            activeTimer(timer);
        } else {
            timer->state = TIMER_IDLE;
            BiListAppend(&timerLibContext.idelTimers, (BiNode *)timer);
        }
    }
}

static void sourceTaskEntry(void *userParam) {
    uint32_t baseTimerInterval = *(uint32_t *)userParam;

    while(!timerLibContext.timerExit) {
        timerLibContext.timerSrcRunning = true;
        TriggerSourcetimer();
        ThreadSleep(baseTimerInterval);
    }

    timerLibContext.timerSrcRunning = false;
}

static void timerTaskEntry(void *userParam) {
    (void)userParam;
    while (!timerLibContext.timerExit) {
        uint32_t event = EventTake(timerLibContext.event, TIMER_EVENTS, WAIT_FOREVER);
        if (TIMER_DESTRUCT_EVENT == event) {
            break;
        }
        if (TIMER_STOP_EVENT != event) {
            if (TIMER_SRC_EVENT == event) {
                timerLibContext.timerTicks++;
            }
            
            LOCK(&timerLibContext.timerLock);
            TimerObject *timer = (TimerObject *)BiListHead(&timerLibContext.activeTimers);
            while (timer) {
                if (timer->expire > timerLibContext.timerTicks) {
                    break;
                }
                TimerObject *nexTimer = (TimerObject *)BiNodeNext((BiNode *)timer);
                handleActiveTimer(timer);
                timer = nexTimer;
            }
            UNLOCK(&timerLibContext.timerLock);
        }
    }

    releaseTimerLib();
}

int TimerLibInit(TimerSource source, uint32_t srcTIntervalMilliseconds, uint32_t maxTimers) {
    assert(srcTIntervalMilliseconds && maxTimers);
    
    if (timerLibReady) {
        return 0;
    }
    baseIntervalMilliseconds = srcTIntervalMilliseconds;

    BiListInit(&timerLibContext.activeTimers);
    BiListInit(&timerLibContext.idelTimers);
    timerLibContext.timerTicks = 0;
    timerLibContext.timerExit = false;
    MutexInit(&timerLibContext.timerLock);
    timerLibContext.event = EventCreate();
    
    timerLibContext.timerTask = ThreadCreate("TimerTask", timerTaskEntry, 0, 2, &timerLibContext);

    if (source == TIMER_SRC_THREAD)
        timerLibContext.srcTask = ThreadCreate("SrcTimerTask", sourceTaskEntry, 0, 1, &baseIntervalMilliseconds);
    else
        timerLibContext.srcTask = 0;

    timerLibReady = true;
    return 0;
}

void TriggerSourcetimer(void) {
    EventGive(timerLibContext.event, TIMER_SRC_EVENT);
}

int TimerLibDestroy(void) {
    if (!timerLibReady) {
        return 0;
    }
    timerLibContext.timerExit = true;
    EventGive(timerLibContext.event, TIMER_DESTRUCT_EVENT);
    ThreadSleep(10);
    while(timerLibReady || timerLibContext.timerSrcRunning) {
        ThreadSleep(10);
    }
    ThreadDestroy(timerLibContext.timerTask);
    if (timerLibContext.srcTask) {
        ThreadDestroy(timerLibContext.srcTask);
        timerLibContext.srcTask = 0;
    }
    EventDestroy(timerLibContext.event);
    return 0;
}

TimerId TimerCreate(TimerFunc func, void* userParam) {
    assert(func);

    TimerObject *timer = (TimerObject*)MemAlloc(sizeof(TimerObject));
    if (NULL == timer) {
        return 0;
    }
    memset(timer, 0, sizeof(TimerObject));
    timer->func = func;
    timer->userData = userParam;
    timer->state = TIMER_IDLE;

    LOCK(&timerLibContext.timerLock);
    BiListAppend(&timerLibContext.idelTimers, (BiNode *)timer);
    UNLOCK(&timerLibContext.timerLock);

    return (TimerId)timer;
}

int TimerDelete(TimerId timerId) {
    assert(timerId);

    TimerObject *timer = (TimerObject *)timerId;
    TimerStop(timerId);
    LOCK(&timerLibContext.timerLock);
    BiNodeRemoveFromList((BiNode *)timer);
    UNLOCK(&timerLibContext.timerLock);

    MemFree(timer);
    return 0;
}

int TimerStart(TimerId timerId, uint32_t timerInterval, TimerType type) {
    assert(timerId);

    TimerObject *timer = (TimerObject *)timerId;
    LOCK(&timerLibContext.timerLock);
    BiNodeRemoveFromList((BiNode *)timer);
    timer->timerLen = timerInterval / baseIntervalMilliseconds;
    timer->type = type;

    activeTimer(timer);
    UNLOCK(&timerLibContext.timerLock);

    if (timerInterval == 0) {
        EventGive(timerLibContext.event, TIMER_START_EVENT);
    }

    return 0;
}

int TimerStop(TimerId timerId) {
    assert(timerId);

    TimerObject *timer = (TimerObject *)timerId;

    LOCK(&timerLibContext.timerLock);
    if (timer->state == TIMER_IDLE && BiNodeGetList(&(timer->node)) == &timerLibContext.idelTimers) {
        UNLOCK(&timerLibContext.timerLock);
        return 0;
    }
    BiNodeRemoveFromList((BiNode *)timer);
    timer->state = TIMER_IDLE;
    BiListAppend(&timerLibContext.idelTimers, (BiNode *)timer);
    UNLOCK(&timerLibContext.timerLock);

    EventGive(timerLibContext.event, TIMER_STOP_EVENT);

    return 0;
}

TimerState TimerGetState(TimerId timerId) {
    assert(timerId);

    TimerObject *timer = (TimerObject *)timerId;
    return timer->state;
}
