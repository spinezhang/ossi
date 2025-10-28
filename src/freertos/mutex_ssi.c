#include "mutex_ssi.h"
#include <assert.h>

#ifdef __FREERTOS__

int MutexInit(MutexId *mutexId) {
    assert(mutexId);

    SemaphoreHandle_t semaphore = xSemaphoreCreateRecursiveMutex();
    if (semaphore == NULL) {
        return MUTEX_ERR_SYS;
    }
    *mutexId = semaphore;
    return 0;
}

int MutexDestroy(MutexId *mutexId) {
    assert(mutexId && *mutexId);

    vSemaphoreDelete(*mutexId);
    return 0;
}

int MutexTake(MutexId *mutexId, int timeout) {
    assert(mutexId && *mutexId);

    TickType_t waitTick = portMAX_DELAY;
    if (timeout != WAIT_FOREVER)
        waitTick = configTICK_RATE_HZ * timeout / 1000;
    if (pdTRUE != xSemaphoreTakeRecursive(*mutexId, waitTick)) {
        return MUTEX_ERR_TIMEOUT;
    }
    return 0;
}

int MutexGive(MutexId *mutexId) {
    assert(mutexId && *mutexId);

    xSemaphoreGiveRecursive(*mutexId);
    return 0;
}

#endif