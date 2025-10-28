#include "serial_transmission.h"

#include <assert.h>
#include <stdatomic.h>

#include "thread_ssi.h"
#include "queue_ssi.h"
#include "memory_ssi.h"
#include "event_ssi.h"

#define MAX_SERIAL_PORT 16
const int sendTimeout = 100;

enum {
    SERIAL_SEND_EVENT = 1,
    SERIAL_RECV_EVENT = 2,
    SERIAL_ERROR_EVENT = 4
};

typedef struct {
    SerialType          type;
    PortId              port;
    int                 msgSize;
    int                 recvTimeout;
    HardwareOperations  operations;
    ReceiveFunc         receiveFunc;
    EventId             rxEvent;
    EventId             txEvent;
    uint8_t             *sentData;
    uint8_t             *receivedData;
    int                 sentLength;
    int                 receivedLength;
} SerialInstance;

SerialInstance serials[MAX_SERIAL_PORT];
_Atomic int serialCount = 0;

static int waitEvent(EventId eventId, int event2Wait, int dataLength, int timeout) {
    int event = EventTake(eventId, event2Wait | SERIAL_ERROR_EVENT, timeout);
    if (event == event2Wait)
        return dataLength;
    else if (event == SERIAL_ERROR_EVENT) {
        return -1;
    } else {
        return EVENT_ERR_TIMEOUT;
    }
}

static void readCallback(PortId port, uintptr_t userContext, int status, uint8_t *data, uint32_t length) {
    (void)port;
    SerialInstance *instance = (SerialInstance *)userContext;
    instance->receivedData = data;
    instance->receivedLength = length;
    if (status == 0) {
        EventGive(instance->rxEvent, SERIAL_RECV_EVENT);
    } else {
        EventGive(instance->rxEvent, SERIAL_ERROR_EVENT);
    }
}

static void serialReceiveTask(void *userParam) {
    SerialInstance *instance = (SerialInstance *)userParam;
    uint8_t *buffer = (uint8_t *)MemAlloc(instance->msgSize);
    if (NULL == buffer)
        return;

    while (1) {
        size_t receivedLen = 0;
        if (instance->operations.receiveBlock) {
            receivedLen = instance->operations.receiveBlock(instance->port, buffer, instance->msgSize);
            if (NULL != instance->receiveFunc)
                instance->receiveFunc((SerialId)instance, buffer, receivedLen);   
        } else {
            receivedLen = instance->operations.receive(instance->port, buffer, instance->msgSize, readCallback, (uintptr_t)instance);
            if (receivedLen == 0) {
                int receivedLen = waitEvent(instance->rxEvent, SERIAL_RECV_EVENT, instance->msgSize, instance->recvTimeout);
                if (receivedLen != -1 || instance->sentLength > 0) {
                    receivedLen = instance->receivedLength;
                }
            } else {
                receivedLen = -1;
            }
            if (NULL != instance->receiveFunc)
                instance->receiveFunc((SerialId)instance, instance->receivedData, receivedLen);   
        }
    }

    MemFree(buffer);
}

SerialId SerialInit(SerialType type, PortId port, int msgSize, int recvTimeout, HardwareOperations *operations, ReceiveFunc receiveFunc) {
    assert(operations != NULL);
    assert(operations->receive != NULL || operations->receiveBlock != NULL);
    assert(operations->send != NULL || operations->sendBlock != NULL);
    assert(receiveFunc != NULL);

    if (serialCount >= MAX_SERIAL_PORT) {
        return 0; // No more serial ports available
    }

    SerialInstance *instance = &serials[serialCount];
    
    atomic_fetch_add(&serialCount, 1);
    instance->type = type;
    instance->port = port;
    instance->msgSize = msgSize;
    instance->recvTimeout = recvTimeout;
    instance->operations = *operations;
    instance->receiveFunc = receiveFunc;
    
    // When there is not block function, use event to do block mode sending/receiving
    if (operations->receiveBlock == NULL)
        instance->rxEvent = EventCreate();
    if (operations->sendBlock == NULL)
        instance->txEvent = EventCreate();

    if (operations->init) {
        operations->init(port);
    }
    (void)ThreadCreate("serialReceiveTask", serialReceiveTask, 0, 3, instance);
    
    return (SerialId)instance;
}

static void sendCallback(PortId port, uintptr_t userContext, int status, uint8_t *data, uint32_t length) {
    (void)port;
    SerialInstance *instance = (SerialInstance *)userContext;
    instance->sentData = data;
    instance->sentLength = length;
    if (status == 0) {
        EventGive(instance->txEvent, SERIAL_SEND_EVENT);
    } else {
        EventGive(instance->txEvent, SERIAL_ERROR_EVENT);
    }
}

int SerialSend(SerialId id, uint8_t *buffer, size_t length) {
    assert(id != 0 && buffer != NULL);
    SerialInstance *instance = (SerialInstance *)id;
    assert(length >0);

    if (instance->operations.sendBlock)
        return instance->operations.sendBlock(instance->port, buffer, length);
    else {
       int result = instance->operations.send(instance->port, buffer, length, sendCallback, (uintptr_t)instance);
       if (result < 0)
           return result;
       
        int sentLen = waitEvent(instance->rxEvent, SERIAL_SEND_EVENT, length, sendTimeout);
        if (sentLen != -1 || instance->sentLength > 0) {
            sentLen = instance->sentLength;
        }
        return sentLen;
    }
}
