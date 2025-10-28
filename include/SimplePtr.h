#pragma once

#include <new>
#include <cstddef>
#include <atomic>
#include "memory_ssi.h"

#ifdef __FREERTOS__
void* operator new(std::size_t size);
void* operator new[](std::size_t size);
void* operator new(std::size_t size, const std::nothrow_t&) noexcept;
void operator delete(void* ptr) noexcept;
void operator delete[](void* ptr) noexcept;
void operator delete(void* ptr, std::size_t size) noexcept;
#endif

class RefCounted {
public:
    RefCounted() : ref_count_(0) {}
    virtual ~RefCounted() = default;

    void AddRef() { ref_count_.fetch_add(1, std::memory_order_relaxed); }
    void Release() {
        if (ref_count_.fetch_sub(1, std::memory_order_release) == 1) {
            std::atomic_thread_fence(std::memory_order_acquire);
            delete this;
        }
    }

private:
    std::atomic<int> ref_count_;
};

template <typename T>
class SimplePtr {
public:
    SimplePtr() : ptr_(nullptr) {}
    SimplePtr(T* p) : ptr_(p) {
        if (ptr_) ptr_->AddRef();
    }

    SimplePtr(const SimplePtr& other) : ptr_(other.ptr_) {
        if (ptr_) ptr_->AddRef();
    }

    SimplePtr(SimplePtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    ~SimplePtr() {
        if (ptr_) ptr_->Release();
    }

    SimplePtr& operator=(const SimplePtr& other) {
        if (this != &other) {
            if (ptr_) ptr_->Release();
            ptr_ = other.ptr_;
            if (ptr_) ptr_->AddRef();
        }
        return *this;
    }

    SimplePtr& operator=(SimplePtr&& other) noexcept {
        if (this != &other) {
            if (ptr_) ptr_->Release();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    T* get() const { return ptr_; }
    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }

private:
    T* ptr_;
};
