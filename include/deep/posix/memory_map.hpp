#ifndef DEEP_POSIX_MEMORYMAP_HPP_INCLUDED
#define DEEP_POSIX_MEMORYMAP_HPP_INCLUDED

#include "deep/posix/descriptor.hpp"
#include "deep/posix/memory_map_available.hpp"

#include "deep/core/flags.hpp"
#include "deep/core/expected.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_POSIX_VISIBILITY_ENUM memory_protection
{
    exec    = 0x00,
    read    = 0x01,
    write   = 0x02,
    none    = 0x04
};

enum class DEEPBASE_POSIX_VISIBILITY_ENUM memory_map_flag
{
    map_shared              = 0x00,
#ifdef DEEP_POSIX_MEMORY_MAP_SHARED_VALIDATE
    map_shared_validate     = 0x01,
#endif
    map_private             = 0x02,
#ifdef DEEP_POSIX_MEMORY_MAP_32BIT
    map_32bit               = 0x04,
#endif
    map_anonymous           = 0x08,
    map_denywrite           = 0x10,
    map_executable          = 0x20,
    map_file                = 0x40,
    map_fixed               = 0x80,
#ifdef DEEP_POSIX_MEMORY_MAP_FIXED_NOREEPLACE
    map_fixed_noreplace     = 0x100,
#endif
    map_growsdown           = 0x200,
    map_hugetlb             = 0x400,
#ifdef DEEP_POSIX_MEMORY_MAP_HUGE_2MB
    map_huge_2mb            = 0x800,
#endif
#ifdef DEEP_POSIX_MEMORY_MAP_HUGE_1GB
    map_huge_1gb            = 0x1000,
#endif
    map_locked              = 0x2000,
    map_nonblock            = 0x4000,
    map_noreserve           = 0x8000,
    map_populate            = 0x10000,
    map_stack               = 0x20000,
#ifdef DEEP_POSIX_MEMORY_MAP_SYNC
    map_sync                = 0x40000,
#endif
    map_uninitialized       = 0x80000,
};

DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void *, deep::posix::error_code> mmap(void * addr, std::size_t size, const deep::core::flags<deep::posix::memory_protection> &protection, const deep::core::flags<deep::posix::memory_map_flag> &map_flags, const descriptor &descriptor, ::off_t offset);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> munmap(void * addr, std::size_t size);

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct is_flag<deep::posix::memory_protection> : std::true_type {};
template <> struct is_flag<deep::posix::memory_map_flag> : std::true_type {};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_POSIX_MEMORYMAP_HPP_INCLUDED */
