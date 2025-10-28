#include "semaphore_ssi.h"
#include "memory_ssi.h"

#ifdef __ZEPHYR__
#include <zephyr/kernel.h>
#include <assert.h>


SemaphoreId SemaphoreCreate(int maxCount, int initialCount) {
    struct k_sem *semaphore = (struct k_sem *)MemAlloc(sizeof(struct k_sem));
    if (semaphore == NULL) {
        return 0;
    }

    if (k_sem_init(semaphore, initialCount, maxCount) != 0) {
        MemFree(semaphore);
        return 0;
    }
    return (SemaphoreId)semaphore;
}

int SemaphoreDestroy(SemaphoreId semaphoreID) {
    assert(semaphoreID);

    struct k_sem *semaphore = (struct k_sem *)semaphoreID;
    MemFree(semaphore);
    return 0;
}

int SemaphoreTake(SemaphoreId semaphoreID, int timeout) {
    assert(semaphoreID);

    k_timeout_t wait_time;
    if (timeout == WAIT_FOREVER) {
        wait_time = K_FOREVER;
    } else {
        wait_time = K_MSEC(timeout);
    }

    if (k_sem_take((struct k_sem *)semaphoreID, wait_time) != 0) {
        return SEMAPHORE_ERR_TIMEOUT;
    }
    return 0;
}

int SemaphoreGive(SemaphoreId semaphoreID) {
    assert(semaphoreID);

    k_sem_give((struct k_sem *)semaphoreID);
    return 0;
}

int SemaphoreGetCount(SemaphoreId semaphoreID) {
    assert(semaphoreID);
    return k_sem_count_get((struct k_sem *)semaphoreID);
}

#endif
