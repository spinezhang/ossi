#ifndef thread_ssi_H__
#define thread_ssi_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdlib.h>

#define THREAD_ERR_BASE		-1000
#define THREAD_ERR_PARAM	(THREAD_ERR_BASE - 1)
#define THREAD_ERR_SYS	    (THREAD_ERR_BASE - 2)

typedef uintptr_t ThreadId;
typedef void (* ThreadEntry)(void *pParam);

ThreadId ThreadCreate(char *threadName, ThreadEntry entryFunc, int stackSize, int priority, void *userParam);

int ThreadDestroy(ThreadId threadId);

int ThreadPrioritySet(ThreadId threadId, int priority);

int ThreadPriorityGet(ThreadId threadId);

int ThreadSleep(int sleepTime);

int ThreadSuspend(ThreadId threadId);

int ThreadResume(ThreadId threadId);

int ThreadJoin(ThreadId threadId, void **valuePtr);

void OsKernelStart(void);

#ifdef __cplusplus
}
#endif

#endif/*thread_ssi_H__*/
