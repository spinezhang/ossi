#ifndef event_H__
#define event_H__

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

#define EVENT_ERR_BASE		-3000
#define EVENT_ERR_PARAM	    (EVENT_ERR_BASE - 1)
#define EVENT_ERR_SYS		(EVENT_ERR_BASE - 2)
#define EVENT_ERR_TIMEOUT	(EVENT_ERR_BASE - 3)

typedef uintptr_t EventId;

EventId EventCreate(void);

int EventDestroy(EventId eventId);

int EventTake(EventId eventId, int waitBits, int timeout);

int EventGive(EventId eventId, int eventValue);
#ifdef __FREERTOS__
int EventGiveFromISR(EventId eventId, uint32_t eventValue);
#endif

#ifdef __cplusplus
}
#endif

#endif
