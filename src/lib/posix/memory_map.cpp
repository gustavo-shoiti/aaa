#include "deep/posix/memory_map.hpp"
#include "deep/posix/descriptor_p.hpp"

// Para MAP_HUGE_2MB e MAP_HUGE_1GB
#include <linux/mman.h>

#include <sys/mman.h>

namespace {

int get_integer_value(deep::core::flags<deep::posix::memory_protection> protection)
{
    int prot = 0;

    if (protection & deep::posix::memory_protection::exec)
        prot |= PROT_EXEC;

    if (protection & deep::posix::memory_protection::read)
        prot |= PROT_READ;

    if (protection & deep::posix::memory_protection::write)
        prot |= PROT_WRITE;

    if (protection & deep::posix::memory_protection::none)
        prot |= PROT_NONE;

    return prot;
}

int get_integer_value(const deep::core::flags<deep::posix::memory_map_flag> &flags)
{
    int value = 0;

    if (flags & deep::posix::memory_map_flag::map_shared)
        value |= MAP_SHARED;

#ifdef DEEP_POSIX_MEMORY_MAP_SHARED_VALIDATE
    if (flags & deep::posix::memory_map_flag::map_shared_validate)
        value |= MAP_SHARED_VALIDATE;
#endif

    if (flags & deep::posix::memory_map_flag::map_private)
        value |= MAP_PRIVATE;

#ifdef DEEP_POSIX_MEMORY_MAP_32BIT
    if (flags & deep::posix::memory_map_flag::map_32bit)
        value |= MAP_32BIT;
#endif

    if (flags & deep::posix::memory_map_flag::map_anonymous)
        value |= MAP_ANONYMOUS;

    if (flags & deep::posix::memory_map_flag::map_denywrite)
        value |= MAP_DENYWRITE;

    if (flags & deep::posix::memory_map_flag::map_executable)
        value |= MAP_EXECUTABLE;

    if (flags & deep::posix::memory_map_flag::map_file)
        value |= MAP_FILE;

    if (flags & deep::posix::memory_map_flag::map_fixed)
        value |= MAP_FIXED;

#ifdef DEEP_POSIX_MEMORY_MAP_FIXED_NOREEPLACE
    if (flags & deep::posix::memory_map_flag::map_fixed_noreplace)
        value |= MAP_FIXED_NOREPLACE;
#endif

    if (flags & deep::posix::memory_map_flag::map_growsdown)
        value |= MAP_GROWSDOWN;

    if (flags & deep::posix::memory_map_flag::map_hugetlb)
        value |= MAP_HUGETLB;

#ifdef DEEP_POSIX_MEMORY_MAP_HUGE_2MB
    if (flags & deep::posix::memory_map_flag::map_huge_2mb)
        value |= MAP_HUGE_2MB;
#endif

#ifdef DEEP_POSIX_MEMORY_MAP_HUGE_1GB
    if (flags & deep::posix::memory_map_flag::map_huge_1gb)
        value |= MAP_HUGE_1GB;
#endif

    if (flags & deep::posix::memory_map_flag::map_locked)
        value |= MAP_LOCKED;

    if (flags & deep::posix::memory_map_flag::map_nonblock)
        value |= MAP_NONBLOCK;

    if (flags & deep::posix::memory_map_flag::map_noreserve)
        value |= MAP_NORESERVE;

    if (flags & deep::posix::memory_map_flag::map_populate)
        value |= MAP_POPULATE;

    if (flags & deep::posix::memory_map_flag::map_stack)
        value |= MAP_STACK;

#ifdef DEEP_POSIX_MEMORY_MAP_SYNC
    if (flags & deep::posix::memory_map_flag::map_sync)
        value |= MAP_SYNC;
#endif

#ifdef DEEP_POSIX_MEMORY_MAP_UNINITIALIZED
    if (flags & deep::posix::memory_map_flag::map_uninitialized)
        value |= MAP_UNINITIALIZED;
#endif

    return value;
}

}

deep::core::expected<void *, deep::posix::error_code> deep::posix::mmap(void * addr, std::size_t size, const deep::core::flags<deep::posix::memory_protection> &protection, const deep::core::flags<deep::posix::memory_map_flag> &map_flags, const descriptor &descriptor, ::off_t offset)
{
    auto d = deep::core::pimpl::get(&descriptor);

    int prot = get_integer_value(protection);
    int flags = get_integer_value(map_flags);

    void * ptr = ::mmap(addr, size, prot, flags, d, offset);
    if (ptr == MAP_FAILED)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return ptr;
}

deep::core::expected<void, deep::posix::error_code> deep::posix::munmap(void * addr, std::size_t size)
{
    if (::munmap(addr, size) == -1)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}
