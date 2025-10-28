#ifndef memory_H__
#define memory_H__


#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>
#include <stdint.h>

void* MemAlloc(size_t size);
void MemFree(void* data);

#ifdef __cplusplus
}
#endif

#endif
