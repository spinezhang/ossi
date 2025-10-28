#include "queue_ssi.h"

#ifdef POSIX
#include <assert.h>
#include <string.h>

#include "bilist.h"
#include "memory_ssi.h"
#include "mutex_ssi.h"
#include "semaphore_ssi.h"

typedef struct {
    BiNode node;
    uint8_t content[0];
} Msg;

typedef struct {
    MutexId         lock;
    Msg             *msgBuffer;
    uint32_t        msgSize;
    SemaphoreId    semReceive;
    SemaphoreId    semSend;
    BiList          queueList;
    BiList          freeList;
} Queue;

QueueId QueueCreate(uint32_t queueLen, uint32_t msgSize) {
    assert(queueLen > 0 && msgSize > 0);

    int msgNodeLen = (sizeof(Msg)+msgSize);
    Msg *msgBuffer = (Msg *)MemAlloc(queueLen * msgNodeLen);
    if (NULL == msgBuffer) {
        return 0;
    }
    Queue *queue = (Queue *)MemAlloc(sizeof(Queue));
    if (NULL == queue) {
        MemFree(msgBuffer);
        return 0;
    }
    queue->semReceive = SemaphoreCreate(queueLen, 0);
    if (!queue->semReceive) {
        MemFree(msgBuffer);
        MemFree(queue);
        return 0;
    }
    queue->semSend = SemaphoreCreate(queueLen, queueLen);
    if (!queue->semReceive) {
        MemFree(msgBuffer);
        SemaphoreDestroy(queue->semReceive);
        MemFree(queue);
        return 0;
    }

    MutexInit(&queue->lock);
    queue->msgBuffer = msgBuffer;
    queue->msgSize = msgSize;
    BiListInit(&queue->queueList);
    BiListInit(&queue->freeList);
    for (size_t i = 0; i < queueLen; i++) {
        Msg *msg = (Msg *)((char *)msgBuffer + i*msgNodeLen);
        BiListAppend(&queue->freeList, (BiNode *)msg);
    }

    return (QueueId)queue;
}

int QueueDestroy (QueueId queueId) {
    assert(queueId);

    Queue *queue = (Queue *)queueId;
    MutexTake(&queue->lock, WAIT_FOREVER);
    BiListDestroy(&queue->freeList);
    BiListDestroy(&queue->queueList);
    SemaphoreDestroy(queue->semReceive);
    SemaphoreDestroy(queue->semSend);
    MemFree(queue->msgBuffer);
    MutexGive(&queue->lock);
    
    MutexDestroy(&queue->lock);
    MemFree(queue);
    return 0;
}

int QueueReceive(QueueId queueId, void *msgBuf, int timeout) {
    assert(queueId && msgBuf);

    Queue *queue = (Queue *)queueId;
    int result = SemaphoreTake(queue->semReceive, timeout);
    if (0 == result) {
        MutexTake(&queue->lock, WAIT_FOREVER);
        Msg *msg = (Msg *)BiListPopHead(&queue->queueList);
        memcpy(msgBuf, msg->content, queue->msgSize);
        BiListAppend(&queue->freeList, (BiNode *)msg);
        SemaphoreGive(queue->semSend);
        MutexGive(&queue->lock);
        return 0;
    } else if(SEMAPHORE_ERR_TIMEOUT == result)
        return QUEUE_ERR_TIMEOUT;
    else
        return -1;
}

int QueuePeek(QueueId queueId, void *msgBuf, int timeout) {
    assert(queueId && msgBuf);

    Queue *queue = (Queue *)queueId;
    int result = SemaphoreTake(queue->semReceive, timeout);
    if (0 == result) {
        SemaphoreGive(queue->semReceive); // return the taken semaphore
        MutexTake(&queue->lock, WAIT_FOREVER);
        Msg *msg = (Msg *)BiListHead(&queue->queueList);
        memcpy(msgBuf, msg->content, queue->msgSize);
        MutexGive(&queue->lock);
        return 0;
    } else if(SEMAPHORE_ERR_TIMEOUT == result)
        return QUEUE_ERR_TIMEOUT;
    else
        return -1;
}

int QueueSend(QueueId queueId, void *msgBuf, int timeout) {
    assert(queueId && msgBuf);

    Queue *queue = (Queue *)queueId;
    int result = SemaphoreTake(queue->semSend, timeout);
    if (0 == result) {
        MutexTake(&queue->lock, WAIT_FOREVER);
        Msg *msg = (Msg *)BiListPopHead(&queue->freeList);
        memcpy(msg->content, msgBuf, queue->msgSize);
        BiListAppend(&queue->queueList, (BiNode *)msg);
        SemaphoreGive(queue->semReceive);
        MutexGive(&queue->lock);
        return 0;
    } else if(SEMAPHORE_ERR_TIMEOUT == result)
        return QUEUE_ERR_TIMEOUT;
    else
        return -1;
}

#endif
