#include "thread_ssi.h"

#ifdef __ZEPHYR__
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/kernel/thread_stack.h>
#include <assert.h>

#define DEFAULT_STACK_SIZE 4096

typedef struct {
    struct k_thread osThreadData;
    ThreadEntry entryFunc;
    void *userParam;
    int priority;
    k_tid_t tid;
    K_KERNEL_STACK_MEMBER(stack, DEFAULT_STACK_SIZE);
} TheadObject;

static void threadEntry(void *p1, void *p2, void *p3) {
    TheadObject *threadObj = (TheadObject *)p1;
    threadObj->entryFunc(threadObj->userParam);
}

ThreadId ThreadCreate(char *threadName, ThreadEntry entryFunc, int stackSize, int priority, void *userParam) {
    assert(entryFunc);
    // if (stackSize <= 0) {
    //     stackSize = DEFAULT_STACK_SIZE;
    // }

    TheadObject *threadObj = (TheadObject *)k_malloc(sizeof(TheadObject));
    if (NULL == threadObj) {
        return 0;
    }
    // k_thread_stack_t* threadStack = k_thread_stack_alloc(stackSize, 0);
    // if (NULL == threadObj) {
    //     k_free(threadObj);
    //     return 0;
    // }

    threadObj->entryFunc = entryFunc;
    threadObj->userParam = userParam;
    threadObj->priority = priority;
    // threadObj->stack = threadStack;
    // strncpy(threadObj->name, threadName, MAX_TASK_NAME_LEN-1);

    threadObj->tid = k_thread_create(&threadObj->osThreadData, threadObj->stack, DEFAULT_STACK_SIZE, threadEntry,
                                     threadObj, NULL, NULL, K_PRIO_COOP(priority), 0, K_NO_WAIT);

    if (NULL == threadObj->tid) {
        k_free(threadObj);
        return 0;
    }
    k_thread_name_set(threadObj->tid, threadName);

    return (ThreadId)threadObj;
}

int ThreadDestroy(ThreadId threadId) {
    assert(threadId);

    TheadObject *threadObj = (TheadObject *)threadId;
    k_thread_abort(threadObj->tid);
    k_free(threadObj);

    return 0;
}

int ThreadPrioritySet(ThreadId threadId, int priority) {
    assert(threadId);

    TheadObject *threadObj = (TheadObject *)threadId;
    k_thread_priority_set(threadObj->tid, priority);
    threadObj->priority = priority;

    return 0;
}

int ThreadPriorityGet(ThreadId threadId) {
    assert(threadId);

    TheadObject *threadObj = (TheadObject *)threadId;
    return threadObj->priority;
}

int ThreadSleep(int sleepTime) {
    k_msleep(sleepTime);
    return 0;
}

int ThreadSuspend(ThreadId threadId) {
    assert(threadId);

    TheadObject *threadObj = (TheadObject *)threadId;
    k_thread_suspend(threadObj->tid);

    return 0;
}

int ThreadResume(ThreadId threadId) {
    assert(threadId);

    TheadObject *threadObj = (TheadObject *)threadId;
    k_thread_resume(threadObj->tid);

    return 0;
}

int ThreadJoin(ThreadId threadId, void **valuePtr) {
    assert(threadId);
    (void)valuePtr;

    TheadObject *threadObj = (TheadObject *)threadId;
    return k_thread_join(&threadObj->osThreadData, K_FOREVER);
}

void OsKernelStart(void) {
    // Zephyr kernel starts automatically
}

#endif
