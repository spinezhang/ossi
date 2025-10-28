#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void* RingBufferId;

RingBufferId  RingBufferCreate(size_t size, bool overwrite);
void    RingBufferDestroy(RingBufferId rbId);
size_t  RingBufferWrite(RingBufferId rbId, const uint8_t *src, size_t length);
size_t  RingBufferRead(RingBufferId rbId, uint8_t *dest, size_t length);
bool    RingBufferIsEmpty(const RingBufferId rbId);
bool    RingBufferIsFull(const RingBufferId rbId);
size_t  RingBufferCapacity(const RingBufferId rbId);
size_t  RingBufferSize(const RingBufferId rbId);
void    RingBufferReset(RingBufferId rbId);

#ifdef __cplusplus
}
#endif

#endif
