#include "mutex_ssi.h"
#include <assert.h>

#ifdef __ZEPHYR__

int MutexInit(MutexId *mutexId) {
    assert(mutexId);

    if (k_mutex_init(mutexId) != 0) {
        return MUTEX_ERR_SYS;
    }
    return 0;
}

int MutexDestroy(MutexId *mutexId) {
    assert(mutexId);
    (void)mutexId;
    // Zephyr mutexes don't need to be destroyed
    return 0;
}

int MutexTake(MutexId *mutexId, int timeout) {
    assert(mutexId);

    k_timeout_t wait_time;
    if (timeout == WAIT_FOREVER) {
        wait_time = K_FOREVER;
    } else {
        wait_time = K_MSEC(timeout);
    }

    if (k_mutex_lock(mutexId, wait_time) != 0) {
        return MUTEX_ERR_TIMEOUT;
    }
    return 0;
}

int MutexGive(MutexId *mutexId) {
    assert(mutexId);

    if (k_mutex_unlock(mutexId) != 0) {
        return MUTEX_ERR_SYS;
    }
    return 0;
}

#endif
