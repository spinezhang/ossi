#include "event_ssi.h"
#include <assert.h>

#ifdef __FREERTOS__
#include "FreeRTOS.h"
#include "semphr.h"
#include "timers.h"
#include "event_groups.h"

EventId EventCreate(void) {
    return (EventId)xEventGroupCreate();
}

int EventDestroy(EventId eventId) {
    assert(eventId);

    vEventGroupDelete((EventGroupHandle_t)eventId);
    return 0;
}

int EventTake(EventId eventId, int waitBits, int timeout) {
    assert(eventId);

    TickType_t waitTick = portMAX_DELAY;
    if (timeout != WAIT_FOREVER)
        waitTick = configTICK_RATE_HZ * timeout / 1000;
    EventBits_t eventRet = xEventGroupWaitBits((EventGroupHandle_t)eventId ,(uint32_t)waitBits, pdTRUE ,pdFALSE, waitTick);
    if (eventRet != 0)
        return eventRet & waitBits;
    if (waitTick != portMAX_DELAY)
        return EVENT_ERR_TIMEOUT;
    return 0;
}

int EventGive(EventId eventId, int eventValue) {
    assert(eventId);

    xEventGroupSetBits((EventGroupHandle_t)eventId, eventValue);
    return 0;
}

int EventGiveFromISR(EventId eventId, uint32_t eventValue) {
    assert(eventId);
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (xEventGroupSetBitsFromISR((EventGroupHandle_t)eventId, eventValue, &xHigherPriorityTaskWoken) != pdFAIL ) {
    /* If xHigherPriorityTaskWoken is now set to pdTRUE then a context
        switch should be requested. The macro used is port specific and will
        be either portYIELD_FROM_ISR() or portEND_SWITCHING_ISR() - refer to
        the documentation page for the port being used. */
        portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
    }
    return 0;
}

#endif