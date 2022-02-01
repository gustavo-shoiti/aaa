#ifndef DEEP_POSIX_OPEN_HPP_INCLUDED
#define DEEP_POSIX_OPEN_HPP_INCLUDED

#include "deep/posix/config.h"

#include "deep/core/flags.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_POSIX_VISIBILITY_ENUM open_flag
{
    read_only       = 0x01,
    write_only      = 0x02,
    read_write      = 0x04,
    append          = 0x08,
    async           = 0x10,
    close_on_exec   = 0x20,
    create          = 0x40,
    direct          = 0x80,
    directory       = 0x100,
    data_sync       = 0x200,
    excl            = 0x400,
    large_file      = 0x800,
    noatime         = 0x1000,
    no_ctty         = 0x2000,
    no_follow       = 0x4000,
    non_block       = 0x8000,
    ndelay          = 0x10000,
    path            = 0x20000,
    sync            = 0x40000,
    temp_file       = 0x80000,
    truncate        = 0x100000
};

enum class DEEPBASE_POSIX_VISIBILITY_ENUM open_mode
{
    irwxu = 0x01,
    irusr = 0x02,
    iwusr = 0x04,
    ixusr = 0x08,
    irwxg = 0x10,
    irgrp = 0x20,
    iwgrp = 0x40,
    ixgrp = 0x80,
    irwxo = 0x100,
    iroth = 0x200,
    iwoth = 0x400,
    ixoth = 0x800,

    /*
     * From "man open":
     * On Linux, the following values are also honored in mode:
     */
    isuid = 0x1000,
    isgid = 0x2000,
    isvtx = 0x4000
};

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct is_flag<deep::posix::open_flag> : std::true_type {};
template <> struct is_flag<deep::posix::open_mode> : std::true_type {};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_POSIX_OPEN_HPP_INCLUDED */
