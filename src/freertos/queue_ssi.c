#include "queue_ssi.h"

#ifdef __FREERTOS__
#include <assert.h>

#include "FreeRTOS.h"
#include "queue.h"

QueueId QueueCreate(uint32_t queueLen, uint32_t msgSize) {
    return (QueueId)xQueueCreate(queueLen, msgSize);
}

int QueueDestroy (QueueId queueId) {
    assert(queueId);

    vQueueDelete((QueueHandle_t)queueId);
    return 0;
}

int QueueReceive(QueueId queueId, void *msgBuf, int timeout) {
    assert(queueId && msgBuf);

    if (WAIT_FOREVER == timeout) {
        timeout = portMAX_DELAY;
    } else {
        timeout = (configTICK_RATE_HZ*timeout)/1000;
    }
    if (pdTRUE == xQueueReceive((QueueHandle_t)queueId, msgBuf, timeout)) {
        return 0;
    }
    return QUEUE_ERR_TIMEOUT;
}

int QueuePeek(QueueId queueId, void *msgBuf, int timeout) {
    assert(queueId && msgBuf);

    if (WAIT_FOREVER == timeout) {
        timeout = portMAX_DELAY;
    } else {
        timeout = (configTICK_RATE_HZ*timeout)/1000;
    }
    if (pdTRUE == xQueuePeek((QueueHandle_t)queueId, msgBuf, timeout)) {
        return 0;
    }
    return QUEUE_ERR_TIMEOUT;
}

int QueueSend(QueueId queueId, void *msgBuf, int timeout) {
    assert(queueId && msgBuf);

    if (WAIT_FOREVER == timeout) {
        timeout = portMAX_DELAY;
    } else {
        timeout = (configTICK_RATE_HZ*timeout)/1000;
    }
    if (pdTRUE == xQueueSend((QueueHandle_t)queueId, msgBuf, timeout)) {
        return 0;
    }
    return QUEUE_ERR_TIMEOUT;
}

int QueueReceiveFromISR(QueueId queueId, void *msgBuf) {
    assert(queueId && msgBuf);

    BaseType_t xTaskWokenByReceive = pdFALSE;
    if (pdTRUE == xQueueReceiveFromISR((QueueHandle_t)queueId, msgBuf, &xTaskWokenByReceive)) {
        return 0;
    }
    return QUEUE_ERR_SYS;
}

int QueuePeekFromISR(QueueId queueId, void *msgBuf) {
    assert(queueId && msgBuf);

    if (pdTRUE == xQueuePeekFromISR((QueueHandle_t)queueId, msgBuf)) {
        return 0;
    }
    return QUEUE_ERR_SYS;
}

int QueueSendFromISR(QueueId queueId, void *msgBuf) {
    assert(queueId && msgBuf);

    BaseType_t xTaskWokenByReceive = pdFALSE;
    if (pdTRUE == xQueueSendFromISR((QueueHandle_t)queueId, msgBuf, &xTaskWokenByReceive)) {
        return 0;
    }
    return QUEUE_ERR_SYS;
}
#endif
