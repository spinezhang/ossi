#include <assert.h>
#include <stdlib.h>

void* MemAlloc(size_t size) {
    assert(size);
    return malloc(size);
}

void MemFree(void* data) {
    assert(data);
    free(data);
}
