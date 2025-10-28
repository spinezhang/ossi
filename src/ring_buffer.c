#include "ring_buffer.h"
#include <string.h>
#include <stdatomic.h>

#include "memory_ssi.h"

typedef struct {
    uint8_t *buffer;
    size_t capacity;
    atomic_size_t  head;
    atomic_size_t  tail;
    atomic_int full;
    int overwrite;
} RingBuffer;

RingBufferId RingBufferCreate(size_t size, bool overwrite) {
    RingBuffer *rb = (RingBuffer *)MemAlloc(sizeof(RingBuffer) + size);
    if (NULL == rb)
        return (RingBufferId)NULL;
    rb->buffer = (uint8_t *)((uint8_t *)rb + sizeof(RingBuffer));
    rb->capacity = size;
    rb->overwrite = overwrite;
    atomic_store(&rb->head, 0);
    atomic_store(&rb->tail, 0);
    atomic_store(&rb->full, 0);
    return (RingBufferId)rb;
}

void RingBufferDestroy(RingBufferId rbId) {
    if (NULL != rbId) {
        MemFree((void *)rbId);
    }
}

bool RingBufferIsEmpty(const RingBufferId rbId) {
    RingBuffer *rb = (RingBuffer *)rbId;
    return (!atomic_load(&rb->full) && atomic_load(&rb->head) == atomic_load(&rb->tail));
}

bool RingBufferIsFull(const RingBufferId rbId) {
    RingBuffer *rb = (RingBuffer *)rbId;
    return (atomic_load(&rb->full) == 1);
}

size_t RingBufferCapacity(const RingBufferId rbId) {
    RingBuffer *rb = (RingBuffer *)rbId;
    return rb->capacity;
}

size_t RingBufferSize(const RingBufferId rbId) {
    RingBuffer *rb = (RingBuffer *)rbId;
    size_t head = atomic_load(&rb->head);
    size_t tail = rb->tail;
    size_t size = rb->capacity;

    if (head == tail)
        return atomic_load(&rb->full) ? size : 0;
    else if (head > tail)
        return head - tail;
    else
        return size - tail + head;
}

void RingBufferReset(RingBufferId rbId) {
    RingBuffer *rb = (RingBuffer *)rbId;
    atomic_store(&rb->head, 0);
    atomic_store(&rb->tail, 0);
    atomic_store(&rb->full, 0);
}

size_t RingBufferWrite(RingBufferId rbId, const uint8_t *src, size_t length) {
    RingBuffer *rb = (RingBuffer *)rbId;
    size_t capacity = rb->capacity;
    size_t tail = rb->tail;
    size_t bytesWritten = 0;

    while (bytesWritten < length) {
        size_t head = atomic_load(&rb->head);
        size_t nextHead = head;

        size_t space;
        bool full = (1 == atomic_load(&rb->full));

        if (!full) {
            if (head >= tail)
                space = capacity - head;
            else
                space = tail - head;
        } else if (rb->overwrite) {
            // Overwrite oldest data
            space = length - bytesWritten;
        } else {
            break; // buffer full, not allowed to overwrite
        }

        size_t toWrite = (length - bytesWritten < space) ? (length - bytesWritten) : space;
        if (toWrite == 0) 
           break;

        if (head + toWrite <= capacity) {
            memcpy(&rb->buffer[head], &src[bytesWritten], toWrite);
            nextHead = head + toWrite;
        } else {
            size_t first = capacity - head;
            memcpy(&rb->buffer[head], &src[bytesWritten], first);
            size_t second = toWrite - first;
            memcpy(&rb->buffer[0], &src[bytesWritten + first], second);
            nextHead = second;
        }

        bytesWritten += toWrite;

        // Compute new head before storing it
        nextHead = (nextHead >= capacity) ? (nextHead - capacity) : nextHead;

        // Handle overwrite: move tail forward if we're going to overwrite data
        if (rb->overwrite) {
            size_t oldSize = RingBufferSize(rb);
            size_t newSize = oldSize + toWrite;
        
            if (newSize > capacity) {
                size_t drop = newSize - capacity;
                size_t newTail = rb->tail + drop;
                if (newTail >= capacity) 
                    newTail -= capacity;
                atomic_store(&rb->tail, newTail);
            }
        }

        // Atomically publish head movement
        atomic_store(&rb->head, nextHead);

        if (atomic_load(&rb->head) == rb->tail)
            atomic_store(&rb->full, 1);
        else
            atomic_store(&rb->full, 0);

        tail = rb->tail;
    }

    return bytesWritten;
}

size_t RingBufferRead(RingBufferId rbId, uint8_t *dest, size_t length) {
    RingBuffer *rb = (RingBuffer *)rbId;
    size_t head = atomic_load(&rb->head);
    size_t tail = rb->tail;
    size_t capacity = rb->capacity;
    size_t bytesRead = 0;
    int full = atomic_load(&rb->full);

    while (bytesRead < length && (head != tail || full)) {
        size_t available = (head >= tail) ? (head - tail) : (capacity - tail);
        if (available == 0 && full)
            available = capacity;
        size_t toRead = (length - bytesRead < available) ? (length - bytesRead) : available;
        if (toRead == 0) 
            break;

        if (tail + toRead <= capacity) {
            memcpy(&dest[bytesRead], &rb->buffer[tail], toRead);
            tail += toRead;
        } else {
            size_t first = capacity - tail;
            memcpy(&dest[bytesRead], &rb->buffer[tail], first);
            size_t second = toRead - first;
            memcpy(&dest[bytesRead + first], &rb->buffer[0], second);
            tail = second;
        }

        if (tail >= capacity) 
            tail -= capacity;
        bytesRead += toRead;

        atomic_store(&rb->tail, tail);
        atomic_store(&rb->full, 0);
        full = 0;
        head = atomic_load(&rb->head);
    }

    return bytesRead;
}