#include "semaphore_ssi.h"

#include <assert.h>

#ifdef __FREERTOS__
#include "FreeRTOS.h"
#include "semphr.h"


SemaphoreId SemaphoreCreate(int maxCount, int initialCount) {
    SemaphoreHandle_t semaphore = xSemaphoreCreateCounting(maxCount, initialCount);
    if (semaphore == NULL) {
        return 0;
    }
    return (SemaphoreId)semaphore;
}

int SemaphoreDestroy(SemaphoreId semaphoreID) {
    assert(semaphoreID);

    vSemaphoreDelete(semaphoreID);
    return 0;
}

int SemaphoreTake(SemaphoreId semaphoreID, int timeout ) {
    assert(semaphoreID);

    TickType_t waitTick = portMAX_DELAY;
    if (timeout != WAIT_FOREVER)
        waitTick = configTICK_RATE_HZ * timeout / 1000;
    if (pdTRUE != xSemaphoreTake((QueueHandle_t)semaphoreID, waitTick)) {
        return SEMAPHORE_ERR_TIMEOUT;
    }
    return 0;
}

int SemaphoreGive(SemaphoreId semaphoreID) {
    assert(semaphoreID);

    xSemaphoreGive((QueueHandle_t)semaphoreID);
    return 0;
}

int SemaphoreGetCount(SemaphoreId semaphoreID) {
    assert(semaphoreID);
    return uxSemaphoreGetCount(semaphoreID);
}

#endif