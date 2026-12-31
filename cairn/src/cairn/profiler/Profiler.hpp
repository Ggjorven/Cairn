#pragma once

#include <cstdlib>
#include <cstddef>
#include <new>

#if CAIRN_PROFILING
    #include <tracy/Tracy.hpp>

    ////////////////////////////////////////////////////////////////////////////////////
    // Memory overrides
    ////////////////////////////////////////////////////////////////////////////////////
    #if CAIRN_MEMORY_PROFILING
        #define cnew new       // NOLINT
        #define cdelete delete // NOLINT

// NOLINTBEGIN
void* operator new(std::size_t size);
void* operator new[](std::size_t size);

void* operator new(std::size_t size, std::align_val_t alignment);
void* operator new[](std::size_t size, std::align_val_t alignment);

void* operator new(std::size_t size, const std::nothrow_t&) noexcept;
void* operator new[](std::size_t size, const std::nothrow_t&) noexcept;

void* operator new(std::size_t size, std::align_val_t alignment, const std::nothrow_t&) noexcept;
void* operator new[](std::size_t size, std::align_val_t alignment, const std::nothrow_t&) noexcept;

void operator delete(void* ptr) noexcept;
void operator delete[](void* ptr) noexcept;

void operator delete(void* ptr, std::size_t size) noexcept;
void operator delete[](void* ptr, std::size_t size) noexcept;

void operator delete(void* ptr, std::align_val_t alignment) noexcept;
void operator delete[](void* ptr, std::align_val_t alignment) noexcept;

void operator delete(void* ptr, std::size_t size, std::align_val_t alignment) noexcept;
void operator delete[](void* ptr, std::size_t size, std::align_val_t alignment) noexcept;

void operator delete(void* ptr, const std::nothrow_t&) noexcept;
void operator delete[](void* ptr, const std::nothrow_t&) noexcept;

void operator delete(void* ptr, std::align_val_t alignment, const std::nothrow_t&) noexcept;
void operator delete[](void* ptr, std::align_val_t alignment, const std::nothrow_t&) noexcept;
    // NOLINTEND
    #endif

    ////////////////////////////////////////////////////////////////////////////////////
    // Profiling macros
    ////////////////////////////////////////////////////////////////////////////////////
    #define CAIRN_MARK_FRAME() FrameMark                // NOLINT
    #define CAIRN_PROFILE_SCOPE(name) ZoneScopedN(name) // NOLINT

#else
    #define CAIRN_MARK_FRAME()        // NOLINT
    #define CAIRN_PROFILE_SCOPE(name) // NOLINT

    #define cnew new       // NOLINT
    #define cdelete delete // NOLINT
#endif
