#ifndef multi_timer_H__
#define multi_timer_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

typedef enum {
    TIMER_SRC_HARDWARE,
    TIMER_SRC_THREAD
} TimerSource;

typedef enum {
    TIMER_CYCLIC=1,
    TIMER_STANDBY,
} TimerType;

typedef enum {
    TIMER_INVALID=0,
    TIMER_ACTIVE,
    TIMER_IDLE,
} TimerState;

typedef uintptr_t TimerId;

typedef int (* TimerFunc)(TimerId timer, void *userParam);

int TimerLibInit(TimerSource source, uint32_t srcTIntervalMilliseconds, uint32_t maxTimers);

// For hardware timer ISR to invoke triggering the base timer event.
void TriggerSourcetimer(void);

int TimerLibDestroy(void);

TimerId TimerCreate(TimerFunc func, void* userParam);

int TimerDelete(TimerId timerId);

int TimerStart(TimerId timerId, uint32_t timerInterval, TimerType type);

int TimerStop(TimerId timerId);

TimerState TimerGetState(TimerId timerId);

#ifdef __cplusplus
}
#endif

#endif /*multi_timer_H__*/

