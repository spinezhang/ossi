#include "semaphore_ssi.h"

#ifdef POSIX
#include "memory_ssi.h"
#include "time_ssi.h"

#include <assert.h>
#include <errno.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <limits.h>

typedef struct {
    int         maxCount;
    int         count;
    sem_t 	    sysSemId;
} SemaphoreObject;

SemaphoreId SemaphoreCreate(int maxCount, int initialCount) {
    assert(initialCount <= maxCount);

    if (maxCount > _POSIX_SEM_VALUE_MAX) {
        return 0;
    }
    SemaphoreObject *semObj = (SemaphoreObject *)MemAlloc(sizeof(SemaphoreObject));

    if (sem_init(&semObj->sysSemId, 0, initialCount) != 0) {
        MemFree(semObj);
        return 0;
    }

    semObj->maxCount = maxCount;
    semObj->count = initialCount;
    return (SemaphoreId)semObj;
}

int SemaphoreDestroy(SemaphoreId semId) {
    assert(semId);

    SemaphoreObject *semObj = (SemaphoreObject *)semId;
    if (sem_destroy(&semObj->sysSemId) != 0) {
        return SEMAPHORE_ERR_SYS;
    }

    MemFree(semObj);
    return 0;
}

int SemaphoreTake(SemaphoreId semId, int timeout) {
    assert(semId);

    SemaphoreObject *semObj = (SemaphoreObject *)semId;
    if (timeout == WAIT_FOREVER) {
        int result = 0;
        do {
            result = sem_wait(&semObj->sysSemId);
            if (result != 0 && (errno == EINTR || errno == EAGAIN)) {
                continue;
            } else {
                break;
            }
        } while (result != 0);
        if (!result) {
            semObj->count--;
            return 0;
        }
        return SEMAPHORE_ERR_SYS;
    } else if (timeout == NO_WAIT) {
        if (sem_trywait(&semObj->sysSemId) == 0) {
            semObj->count--;
            return 0;
        }
        return SEMAPHORE_ERR_SYS;
    } else {
        struct timespec timespec;
        Timeout2Timespec(timeout, &timespec);
        int result = sem_timedwait(&semObj->sysSemId, &timespec);
        if (result == ETIMEDOUT || errno == ETIMEDOUT) {
            return SEMAPHORE_ERR_TIMEOUT;
        } else if (result != 0) {
            return SEMAPHORE_ERR_SYS;
        }
        semObj->count--;
    }

    return 0;
}

int SemaphoreGive(SemaphoreId semId) {
    assert(semId);

    SemaphoreObject *semObj = (SemaphoreObject *)semId;
    if (sem_post(&semObj->sysSemId) != 0) {
        return SEMAPHORE_ERR_SYS;
    }

    semObj->count++;
    return 0;
}

int SemaphoreGetCount(SemaphoreId semId) {
    assert(semId);
    SemaphoreObject *semObj = (SemaphoreObject *)semId;
    return semObj->count;
}

#endif