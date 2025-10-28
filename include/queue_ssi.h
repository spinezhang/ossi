#ifndef MpscQueue_H
#define MpscQueue_H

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

#define QUEUE_ERR_BASE		-2020
#define QUEUE_ERR_PARAM	  (QUEUE_ERR_BASE - 1)
#define QUEUE_ERR_SYS	    (QUEUE_ERR_BASE - 2)
#define QUEUE_ERR_TIMEOUT	(QUEUE_ERR_BASE - 3)

typedef uintptr_t QueueId;

QueueId QueueCreate (uint32_t queueLen, uint32_t msgSize);

int QueueDestroy (QueueId queueId);

int QueueReceive (QueueId queueId, void *msgBuf, int timeout);

int QueuePeek (QueueId queueId, void *msgBuf, int timeout); 

int QueueSend(QueueId queueId, void *msgBuf, int timeout);

#ifdef __FREERTOS__
int QueueReceiveFromISR (QueueId queueId, void *msgBuf);
int QueuePeekFromISR (QueueId queueId, void *msgBuf);
int QueueSendFromISR (QueueId queueId, void *msgBuf);
#endif

#ifdef __cplusplus
}
#endif


#endif // MpscQueue_H
