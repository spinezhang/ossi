#ifndef SEMAPHORE_SSI_H__
#define SEMAPHORE_SSI_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef WAIT_FOREVER
	#define WAIT_FOREVER -1
#endif

#ifndef NO_WAIT				
	#define NO_WAIT 0
#endif

#define SEMAPHORE_ERR_BASE		-2010
#define SEMAPHORE_ERR_PARAM		(SEMAPHORE_ERR_BASE - 1)
#define SEMAPHORE_ERR_SYS		(SEMAPHORE_ERR_BASE - 2)
#define SEMAPHORE_ERR_TIMEOUT	(SEMAPHORE_ERR_BASE - 3)

typedef uintptr_t SemaphoreId;

SemaphoreId SemaphoreCreate(int maxCount, int initialCount);
int SemaphoreDestroy(SemaphoreId semaphoreID);
int SemaphoreTake(SemaphoreId semaphoreID, int timeout );
int SemaphoreGive(SemaphoreId semaphoreID);
int SemaphoreGetCount(SemaphoreId semaphoreID);

#ifdef __cplusplus
}
#endif

#endif
