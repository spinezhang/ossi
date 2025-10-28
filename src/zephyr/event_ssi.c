#include "event_ssi.h"
#include "memory_ssi.h"

#ifdef __ZEPHYR__
#include <zephyr/kernel.h>
#include <assert.h>

typedef struct {
    struct k_event  osEvent;
    struct k_mutex  lock;
    bool            isPosted;
    uint32_t		eventValue;
} EventObject;

EventId EventCreate(void) {
    EventObject *eventObj = (EventObject *)MemAlloc(sizeof(EventObject));
    if (eventObj == NULL) {
        return 0;
    }
    memset(eventObj, 0, sizeof(EventObject));
    k_mutex_init(&eventObj->lock);
    k_event_init(&eventObj->osEvent);
    return (EventId)eventObj;
}

int EventDestroy(EventId eventId) {
    assert(eventId);

    MemFree((void *)eventId);
    return 0;
}

static uint32_t updateEvents(uint32_t events, EventObject *eventObj, uint32_t waitBits) {
    k_mutex_lock(&eventObj->lock, K_FOREVER);
    uint32_t newEvents = events;
	if (eventObj->isPosted && (eventObj->eventValue & waitBits )!= 0) {
        newEvents = eventObj->eventValue & waitBits;
        eventObj->eventValue &= ~waitBits;
        eventObj->isPosted = false;
    }
    k_mutex_unlock(&eventObj->lock);
    return newEvents;
}

uint32_t EventTake(EventId eventId, uint32_t waitBits, int timeout) {
    assert(eventId);

    EventObject *eventObj = (EventObject *)eventId;
    uint32_t events = updateEvents(0, eventObj, waitBits);
    if (events != 0)
        return events;

    k_timeout_t wait_time;
    if (timeout == WAIT_FOREVER) {
        wait_time = K_FOREVER;
    } else {
        wait_time = K_MSEC(timeout);
    }

    events = k_event_wait(&eventObj->osEvent, waitBits, true, wait_time);
    return updateEvents(events, eventObj, waitBits);
}

int EventGive(EventId eventId, uint32_t eventValue) {
    assert(eventId);

    EventObject *eventObj = (EventObject *) eventId;

    k_mutex_lock(&eventObj->lock, K_FOREVER);
    eventObj->eventValue |= eventValue;
    eventObj->isPosted = true;
    k_event_post(&eventObj->osEvent, eventValue);
    k_mutex_unlock(&eventObj->lock);
    return 0;
}

#endif
