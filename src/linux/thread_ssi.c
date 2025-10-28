#include "thread_ssi.h"

#ifdef POSIX
#include <pthread.h>
#include <limits.h>
#include <assert.h>
#include <string.h>


#define MAX_TASK_NAME_LEN 16
#define DEFAULT_STACK_SIZE  8192

typedef void *(*__pthread_start_routine)(void *);

typedef struct {
    pthread_t osThreadId;
    int priority;
    char threadName[MAX_TASK_NAME_LEN];
    void *userContext;
    int stackSize;
    ThreadEntry entryFunc;
} TheadObject;

static pthread_key_t threadKey;


static int threadSetId(TheadObject *threadObj) {
    if (pthread_setspecific(threadKey, threadObj) == 0)
        return 0;

    return -1;
}

static void threadBody(TheadObject *threadObj) {
    threadSetId(threadObj);

    int oldState;
    pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, &oldState);

    threadObj->entryFunc(threadObj->userContext);

    pthread_exit(NULL);
}

/*------------------------------ Public functions ----------------------------------------*/

ThreadId ThreadCreate(char *threadName, ThreadEntry entryFunc,int stackSize, int priority, void *userContext) {
    assert(entryFunc && priority <= 255);

    if (stackSize <= 0)
        stackSize = DEFAULT_STACK_SIZE;
    
    if (0 != stackSize) {
        if (stackSize < PTHREAD_STACK_MIN*4)
            stackSize = PTHREAD_STACK_MIN * 4;
    }

    // setting thread attributes
    pthread_attr_t attr;
    if (pthread_attr_init(&attr)) {
        return 0;
    }
    if (0 != pthread_attr_setstacksize(&attr, stackSize))
        return 0;
    if (pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM) != 0) {
        return 0;
    }
    if (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED) != 0) {
        return 0;
    }
    TheadObject *threadObj = (TheadObject *) malloc(sizeof(TheadObject));
    if (NULL == threadObj) {
        return 0;
    }

    threadObj->stackSize = stackSize;
    threadObj->priority = priority;
    threadObj->entryFunc = entryFunc;
    threadObj->userContext = userContext;
    strncpy(threadObj->threadName, threadName, MAX_TASK_NAME_LEN-1);

    if (pthread_create(&threadObj->osThreadId, &attr, (__pthread_start_routine)threadBody, threadObj) != 0) {
        free(threadObj);
        return 0;
    }

    pthread_attr_destroy(&attr);
    if (priority != 0)
        ThreadPrioritySet((ThreadId)threadObj, priority);

    return (ThreadId)threadObj;
}

int ThreadDestroy(ThreadId threadId) {
    assert(threadId);

    TheadObject *threadObj = (TheadObject *) threadId;
    pthread_cancel(threadObj->osThreadId);
    pthread_join(threadObj->osThreadId, NULL);

    free(threadObj);
    return 0;
}

int ThreadPrioritySet(ThreadId threadId, int newPriority) {
    assert(threadId);

    TheadObject *threadObj = (TheadObject *) threadId;
    int policy, maxPriority, minPriority;
    struct sched_param schedParam;
    if (pthread_getschedparam(threadObj->osThreadId, (int *)&policy, &schedParam)) {
        return THREAD_ERR_SYS;
    }
    if ((maxPriority = sched_get_priority_max(policy)) == -1) {
        return THREAD_ERR_SYS;
    }
    if ((minPriority = sched_get_priority_min(policy)) == -1) {
        return THREAD_ERR_SYS;
    }

    if (newPriority < minPriority)
        newPriority = minPriority;
    else if (newPriority > maxPriority)
        newPriority = maxPriority;
    schedParam.sched_priority = newPriority;
    if (pthread_setschedparam(threadObj->osThreadId, policy, &schedParam) != 0) {
        return THREAD_ERR_SYS;
    }

    return 0;
}

int ThreadPriorityGet(ThreadId threadId) {
    assert(threadId);

    TheadObject *threadObj = (TheadObject *)threadId;
    if (NULL != threadObj)
        return threadObj->priority;
    return -1;
}

ThreadId ThreadIdSelf(void) {
    return (ThreadId)pthread_getspecific(threadKey);
}

int ThreadSleep(int milliseconds) {
    // if (milliseconds == 0)
    //     milliseconds = 10;

    struct timespec rqtp;
    rqtp.tv_sec = milliseconds / 1000;
    rqtp.tv_nsec = (milliseconds % 1000) * 1000000;
    return (nanosleep(&rqtp, NULL) == 0 ? 0 : -1);
}

int ThreadSuspend(ThreadId threadId) {
    (void)threadId;
    return 0;
}

int ThreadResume(ThreadId threadId) {
    (void)threadId;
    return 0;
}

int ThreadJoin(ThreadId threadId, void **valuePtr) {
    assert(threadId);

    TheadObject *threadObj = (TheadObject *)threadId;
    return pthread_join(threadObj->osThreadId, valuePtr);
}

void OsKernelStart(void) {
}

#endif
