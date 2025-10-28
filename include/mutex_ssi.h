#ifndef mutex_ssi_H__
#define mutex_ssi_H__


#ifdef __cplusplus
extern "C" {
#endif

#ifndef WAIT_FOREVER
	#define WAIT_FOREVER -1
#endif

#ifndef NO_WAIT				
	#define NO_WAIT 0
#endif

#ifdef __FREERTOS__
    #include "FreeRTOS.h"
    #include "semphr.h"
    typedef SemaphoreHandle_t   MutexId;
#elif defined(POSIX)
    #include <pthread.h>
    typedef pthread_mutex_t MutexId;
#elif defined(__ZEPHYR__)
    #include <zephyr/kernel.h>
    typedef struct k_mutex MutexId;
#else
    #error "Not support this platform"
#endif

#define LOCK(mutex) MutexTake(mutex, WAIT_FOREVER)
#define UNLOCK(mutex) MutexGive(mutex)

#define MUTEX_ERR_BASE		-2000
#define MUTEX_ERR_PARAM	    (MUTEX_ERR_BASE - 1)
#define MUTEX_ERR_SYS	    (MUTEX_ERR_BASE - 2)
#define MUTEX_ERR_TIMEOUT	(MUTEX_ERR_BASE - 3)

int MutexInit(MutexId *mutexId);

int MutexDestroy(MutexId *mutexId);

int MutexTake(MutexId *mutexId, int nTimeout);

int MutexGive(MutexId *mutexId);

#ifdef __cplusplus
}
#endif

#endif /*mutex_ssi_H__*/
