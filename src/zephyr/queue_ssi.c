#include "queue_ssi.h"
#include "memory_ssi.h"

#ifdef __ZEPHYR__
#include <zephyr/kernel.h>
#include <assert.h>

typedef struct {
    struct k_msgq queue;
    char *buffer;
} QueueObject;

QueueId QueueCreate (uint32_t queueLen, uint32_t msgSize) {
    QueueObject *queueObj = (QueueObject *)MemAlloc(sizeof(QueueObject));
    if (queueObj == NULL) {
        return 0;
    }

    queueObj->buffer = (char *)MemAlloc(queueLen * msgSize);
    if (queueObj->buffer == NULL) {
        MemFree(queueObj);
        return 0;
    }

    k_msgq_init(&queueObj->queue, queueObj->buffer, msgSize, queueLen);
    return (QueueId)queueObj;
}

int QueueDestroy (QueueId queueId) {
    assert(queueId);

    QueueObject *queueObj = (QueueObject *)queueId;
    k_msgq_purge(&queueObj->queue);
    MemFree(queueObj->buffer);
    MemFree(queueObj);
    return 0;
}

int QueueReceive (QueueId queueId, void *msgBuf, int timeout) {
    assert(queueId && msgBuf);

    k_timeout_t wait_time;
    if (timeout == WAIT_FOREVER) {
        wait_time = K_FOREVER;
    } else {
        wait_time = K_MSEC(timeout);
    }

    if (k_msgq_get(&((QueueObject *)queueId)->queue, msgBuf, wait_time) != 0) {
        return QUEUE_ERR_TIMEOUT;
    }
    return 0;
}

int QueuePeek (QueueId queueId, void *msgBuf, int timeout) {
    (void)timeout;
    assert(queueId && msgBuf);

    // k_timeout_t wait_time;
    // if (timeout == WAIT_FOREVER) {
    //     wait_time = K_FOREVER;
    // } else {
    //     wait_time = K_MSEC(timeout);
    // }

    if (k_msgq_peek(&((QueueObject *)queueId)->queue, msgBuf) != 0) {
        return QUEUE_ERR_TIMEOUT;
    }
    return 0;
}

int QueueSend(QueueId queueId, void *msgBuf, int timeout) {
    assert(queueId && msgBuf);

    k_timeout_t wait_time;
    if (timeout == WAIT_FOREVER) {
        wait_time = K_FOREVER;
    } else {
        wait_time = K_MSEC(timeout);
    }

    if (k_msgq_put(&((QueueObject *)queueId)->queue, msgBuf, wait_time) != 0) {
        return QUEUE_ERR_TIMEOUT;
    }
    return 0;
}

#endif
