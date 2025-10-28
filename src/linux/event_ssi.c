#include "event_ssi.h"

#include <assert.h>
#include <errno.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <pthread.h>

#include "memory_ssi.h"
#include "time_ssi.h"


#ifdef POSIX
#include <time.h>

typedef struct {
    uint32_t		eventValue;
    bool            isActive;
	pthread_mutex_t lock;
	pthread_cond_t  sysCondition;
} EventObject;


EventId EventCreate(void) {
    EventObject *eventObj = (EventObject *)MemAlloc(sizeof(EventObject));
    if (NULL == eventObj) {
        return 0;
    }

    memset(eventObj, 0, sizeof(EventObject));
    eventObj->isActive = false;
    if (pthread_mutex_init(&eventObj->lock, NULL) < 0) {
        free(eventObj);
        return 0;
    }
    if (pthread_cond_init(&eventObj->sysCondition, NULL) < 0) {
        pthread_mutex_destroy(&eventObj->lock);
        free(eventObj);
        return 0;
    }
    return (EventId)eventObj;
}

int EventDestroy(EventId eventId) {
    assert(eventId);

    EventObject *eventObj = (EventObject *)eventId;
    pthread_mutex_lock(&eventObj->lock);
    pthread_cond_broadcast(&(eventObj->sysCondition));
    pthread_mutex_unlock(&eventObj->lock);

    int ret = pthread_cond_destroy(&(eventObj->sysCondition));
    if ( ret != 0) {
        return EVENT_ERR_SYS;
    }
    ret = pthread_mutex_destroy(&(eventObj->lock));
    if ( ret != 0) {
        return EVENT_ERR_SYS;
    }
    MemFree(eventObj);
    return 0;
}

int EventTake(EventId eventId, int waitBits, int timeout) {
    assert(eventId);

    EventObject *eventObj = (EventObject *) eventId;
    pthread_mutex_lock(&(eventObj->lock));
    int events = 0;

	if (eventObj->isActive && (eventObj->eventValue & waitBits )!= 0) {
        events = eventObj->eventValue & waitBits;
        eventObj->eventValue &= ~waitBits;
        eventObj->isActive = false;
        pthread_mutex_unlock(&(eventObj->lock));
        return events;
    }
    if (timeout == WAIT_FOREVER) {
        events = pthread_cond_wait(&eventObj->sysCondition, &eventObj->lock);
    } else {
        struct timespec timespec;
        Timeout2Timespec(timeout, &timespec);
        events = pthread_cond_timedwait(&eventObj->sysCondition, &eventObj->lock,  &timespec);
        if (events == ETIMEDOUT) {
            events = EVENT_ERR_TIMEOUT;
        } else if (events < 0 ) {
            events = EVENT_ERR_SYS;
        }
    }

    if (eventObj->isActive && (eventObj->eventValue & waitBits)!= 0) {
        events = eventObj->eventValue & waitBits;
        eventObj->eventValue &= ~waitBits;
    }
    eventObj->isActive = false;
    pthread_mutex_unlock(&(eventObj->lock));
    return events;
}

int EventGive(EventId eventId, int eventValue) {
    assert(eventId);

    EventObject *eventObj = (EventObject *) eventId;
    pthread_mutex_lock(&eventObj->lock);
    eventObj->eventValue |= eventValue;
    eventObj->isActive = true;
    pthread_cond_signal(&eventObj->sysCondition);
    pthread_mutex_unlock(&eventObj->lock);
    return 0;
}
#endif
