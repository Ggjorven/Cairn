#include "Profiler.hpp"

#ifdef _MSC_VER
    #include <malloc.h>
#endif

#if CAIRN_PROFILING && CAIRN_MEMORY_PROFILING
namespace
{

    void* allocate(std::size_t size, std::size_t alignment = 0) // NOLINT
    {
        const auto actualSize = size == 0 ? 1 : size;
        for (;;)
        {
            void* ptr = nullptr;
            if (alignment == 0)
            {
                ptr = std::malloc(actualSize); // NOLINT
            }
            else
            {
    #ifdef _MSC_VER
                ptr = _aligned_malloc(actualSize, alignment);
    #else
                // posix_memalign requires alignment to be at least sizeof(void*).
                if (alignment < sizeof(void*)) // NOLINT
                {
                    alignment = sizeof(void*);
                }
                if (posix_memalign(&ptr, alignment, actualSize) != 0)
                {
                    ptr = nullptr;
                }
    #endif
            }
            if (ptr != nullptr)
            {
                TracyAlloc(ptr, size);
                return ptr;
            }
            const auto handler = std::get_new_handler();
            if (handler == nullptr)
            {
                throw std::bad_alloc();
            }
            handler();
        }
    }

    void release(void* ptr, bool aligned = false) noexcept
    {
        if (ptr == nullptr)
        {
            return;
        }
        TracyFree(ptr);
    #ifdef _MSC_VER
        if (aligned)
        {
            _aligned_free(ptr);
            return;
        }
    #else
        (void)aligned;
    #endif
        std::free(ptr); // NOLINT
    }

}

void* operator new(std::size_t size)
{
    return allocate(size);
}
void* operator new[](std::size_t size)
{
    return allocate(size);
}
void* operator new(std::size_t size, std::align_val_t alignment)
{
    return allocate(size, static_cast<std::size_t>(alignment));
}
void* operator new[](std::size_t size, std::align_val_t alignment)
{
    return allocate(size, static_cast<std::size_t>(alignment));
}

void* operator new(std::size_t size, const std::nothrow_t&) noexcept
{
    try
    {
        return allocate(size);
    }
    catch (...)
    {
        return nullptr;
    }
}
void* operator new[](std::size_t size, const std::nothrow_t&) noexcept
{
    try
    {
        return allocate(size);
    }
    catch (...)
    {
        return nullptr;
    }
}
void* operator new(std::size_t size, std::align_val_t alignment, const std::nothrow_t&) noexcept
{
    try
    {
        return allocate(size, static_cast<std::size_t>(alignment));
    }
    catch (...)
    {
        return nullptr;
    }
}
void* operator new[](std::size_t size, std::align_val_t alignment, const std::nothrow_t&) noexcept
{
    try
    {
        return allocate(size, static_cast<std::size_t>(alignment));
    }
    catch (...)
    {
        return nullptr;
    }
}

void operator delete(void* ptr) noexcept
{
    release(ptr);
}
void operator delete[](void* ptr) noexcept
{
    release(ptr);
}
void operator delete(void* ptr, std::size_t) noexcept
{
    release(ptr);
}
void operator delete[](void* ptr, std::size_t) noexcept
{
    release(ptr);
}
void operator delete(void* ptr, std::align_val_t) noexcept
{
    release(ptr, true);
}
void operator delete[](void* ptr, std::align_val_t) noexcept
{
    release(ptr, true);
}
void operator delete(void* ptr, std::size_t, std::align_val_t) noexcept
{
    release(ptr, true);
}
void operator delete[](void* ptr, std::size_t, std::align_val_t) noexcept
{
    release(ptr, true);
}
void operator delete(void* ptr, const std::nothrow_t&) noexcept
{
    release(ptr);
}
void operator delete[](void* ptr, const std::nothrow_t&) noexcept
{
    release(ptr);
}
void operator delete(void* ptr, std::align_val_t, const std::nothrow_t&) noexcept
{
    release(ptr, true);
}
void operator delete[](void* ptr, std::align_val_t, const std::nothrow_t&) noexcept
{
    release(ptr, true);
}
#endif
