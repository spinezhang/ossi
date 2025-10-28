#include "memory_ssi.h"

#ifdef __ZEPHYR__
#include <zephyr/kernel.h>
#include <assert.h>

void* MemAlloc(size_t size) {
    assert(size > 0);
    return k_malloc(size);
}

void MemFree(void* data) {
    assert(data);
    k_free(data);
}

#endif
