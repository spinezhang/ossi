#include <assert.h>

#ifdef __FREERTOS__
#include <sys/reent.h>
#include "memory_ssi.h"
#include "FreeRTOS.h"

void* MemAlloc(size_t size) {
    assert(size != 0);
    return pvPortMalloc(size);
}

void MemFree(void* data) {
    if(data != NULL) {
        vPortFree(data);
    }
}

#ifndef PLATFORM_HAS_MEM_WRAP
void *__wrap__malloc_r(const struct _reent *reent, size_t size) {
    return MemAlloc(size);
}

void __wrap__free_r(const struct _reent *reent, void* data) {
    return MemFree(data);
}

void *__wrap__calloc_r(const struct _reent *reent, size_t itemCount,size_t size) {
    return pvPortCalloc(itemCount, size);
}

void *__wrap__realloc_r(const struct _reent *reent, void *ptr, size_t size) {
    return pvPortReAlloc(ptr, size);
}
#endif
#endif
