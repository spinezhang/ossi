#include "SimplePtr.h"
#include "memory_ssi.h"

#ifdef __FREERTOS__
void* operator new(std::size_t size) {
    return MemAlloc(size);
}

void* operator new[](std::size_t size) {
    return MemAlloc(size);
}

void* operator new(std::size_t size, const std::nothrow_t&) noexcept {
    if (void* ptr = MemAlloc(size)) {
        return ptr;
    }
    // Fallback to original global nothrow new
    return ::operator new(size, std::nothrow);
}

void operator delete(void* ptr) noexcept {
    MemFree(ptr);
}

void operator delete[](void* ptr) noexcept {
    MemFree(ptr);
}

void operator delete(void* ptr, std::size_t size) noexcept {
    (void)size;
    return operator delete(ptr);
}
#endif