#include "mutex_ssi.h"

#include <assert.h>
#include <errno.h>

#include "time_ssi.h"

#ifdef POSIX

#ifndef LINUX
#define PTHREAD_MUTEX_RECURSIVE_NP PTHREAD_MUTEX_RECURSIVE
#endif


int MutexInit(MutexId *mutexId) {
    assert(mutexId);

    pthread_mutexattr_t attr;

    pthread_mutexattr_init(&attr);
    if (0 != pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE_NP)) {
        return MUTEX_ERR_SYS;
    }
    pthread_mutexattr_setpshared(&attr, PTHREAD_PROCESS_PRIVATE);

    if (pthread_mutex_init(mutexId, &attr)) {
        pthread_mutexattr_destroy(&attr);
        return MUTEX_ERR_SYS;
    }

    pthread_mutexattr_destroy(&attr);
    return 0;
}

int MutexDestroy(MutexId *mutexId) {
    assert(mutexId);

    if (pthread_mutex_destroy(mutexId) != 0) {
        return MUTEX_ERR_SYS;
    }
    return 0;
}

int MutexTake(MutexId *mutexId, int timeout) {
    assert(mutexId);

    if (timeout == WAIT_FOREVER) {
        if (pthread_mutex_lock(mutexId) < 0 && errno != 0) {
            return MUTEX_ERR_SYS;
        }
        return 0;
    } else if (timeout == NO_WAIT) {
        if (pthread_mutex_trylock(mutexId) < 0 && errno != 0) {
            return MUTEX_ERR_SYS;
        }
        return 0;
    } else {
        struct timespec timeSpec;
        Timeout2Timespec(timeout, &timeSpec);
        int result = pthread_mutex_timedlock(mutexId, &timeSpec);
        if (result == ETIMEDOUT) {
            return MUTEX_ERR_TIMEOUT;
        } else if (result != 0) {
            return MUTEX_ERR_SYS;
        }
        return 0;
    }
    return 0;
}

int MutexGive(MutexId *mutexId) {
    assert(mutexId);

    if (pthread_mutex_unlock(mutexId) != 0) {
        return MUTEX_ERR_SYS;
    }
    return 0;
}

#endif