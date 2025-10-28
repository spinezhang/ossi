
#include "unity.h"
#include "unity_registry.h"

#include "multi_timer.h"
#include "event_ssi.h"
#include "time_ssi.h"
#include "thread_ssi.h"

TEST_GROUP(Timer);

EventId timeoutEvent;

TEST_SETUP(Timer) {
	TimerLibInit(TIMER_SRC_THREAD, 100, 100);
	timeoutEvent = EventCreate();
}

TEST_TEAR_DOWN(Timer) {
	TimerLibDestroy();
	EventDestroy(timeoutEvent);
	ThreadSleep(1000); // To wait the previous test timer task exited.
}

#define TIMEOUT_EVENT 123

static int timeroutCallback(TimerId timer, void *param) {
	(void)timer;
	(void)param;
	EventGive(timeoutEvent, TIMEOUT_EVENT);
	return 0;
}

TimerId createTimer(void *pParam) {
	return TimerCreate(timeroutCallback, pParam);
}

static void testTimeout(uint32_t timeout) {
	uint32_t timerStart = GetTimeMilliseconds();
	TimerId timer = createTimer(&timerStart);
	TimerStart(timer, timeout, TIMER_STANDBY);

	// Waiting for the timer expire and callback is invoked.
	int event = EventTake(timeoutEvent, TIMEOUT_EVENT, WAIT_FOREVER);
	TEST_ASSERT_TRUE(event == TIMEOUT_EVENT);

	uint32_t curTime = GetTimeMilliseconds();
	int gap = curTime - timerStart - timeout;
	if (gap < 0)
		gap = -gap;
	TEST_ASSERT_TRUE(gap < 200);
}

TEST(Timer, TimerCreate) {
	TimerId timer = createTimer(NULL);
	TEST_ASSERT_EQUAL(TimerGetState(timer), TIMER_IDLE);
}

TEST(Timer, TimerState) {
	TimerId timer = createTimer(NULL);
	TEST_ASSERT_EQUAL(TimerGetState(timer), TIMER_IDLE);
	TimerStart(timer, 100, TIMER_STANDBY);
	TEST_ASSERT_EQUAL(TimerGetState(timer), TIMER_ACTIVE);
}

TEST(Timer, TimerStop) {
	TimerId timer = createTimer(NULL);
	TimerStart(timer, 2000, TIMER_STANDBY);
	TEST_ASSERT_EQUAL(TimerGetState(timer), TIMER_ACTIVE);
	ThreadSleep(500);  // yield the thread
	TimerStop(timer);
	TEST_ASSERT_EQUAL(TimerGetState(timer), TIMER_IDLE);
}

TEST(Timer, TimerActiveTime) {
	const int timerLen = 1000;
	testTimeout(timerLen);
}

TEST(Timer, ZeroTimer) { 
	testTimeout(0); 
}

TEST_GROUP_RUNNER(Timer)
{
    RUN_TEST_CASE(Timer, TimerCreate);
    RUN_TEST_CASE(Timer, TimerState);
    RUN_TEST_CASE(Timer, TimerStop);
    RUN_TEST_CASE(Timer, ZeroTimer);
    // RUN_TEST_CASE(Timer, TimerActiveTime);
}

REGISTER_TEST_GROUP(Timer);

#ifndef __LINUX__
const char *argv[] = {"UnityTestRunner"};

static void unitTestEntry(void *arg) {
	runUnityTests(1, argv);
}

int main(void) {
	#ifdef __FREERTOS__
	extern void BoardInit(void);
	BoardInit();
	#endif
	(void)ThreadCreate("testThread", unitTestEntry, 0, 7, NULL);

	#ifdef __FREERTOS__
	OsKernelStart();
	exit(1);
	#endif
}
#endif
