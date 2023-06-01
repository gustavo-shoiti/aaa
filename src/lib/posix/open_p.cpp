#include "deep/posix/open_p.hpp"
#include "deep/posix/open_p_available.hpp"

#include <sys/stat.h>
#include <fcntl.h>

int deep::posix::detail::get_integer_posix_mode(const deep::core::flags<deep::posix::open_mode> &mode)
{
    int value = 0;

    if (mode & deep::posix::open_mode::irwxu)
        value |= S_IRWXU;

    if (mode & deep::posix::open_mode::irusr)
        value |= S_IRUSR;

    if (mode & deep::posix::open_mode::iwusr)
        value |= S_IWUSR;

    if (mode & deep::posix::open_mode::ixusr)
        value |= S_IXUSR;

    if (mode & deep::posix::open_mode::irwxg)
        value |= S_IRWXG;

    if (mode & deep::posix::open_mode::irgrp)
        value |= S_IRGRP;

    if (mode & deep::posix::open_mode::iwgrp)
        value |= S_IWGRP;

    if (mode & deep::posix::open_mode::ixgrp)
        value |= S_IXGRP;

    if (mode & deep::posix::open_mode::irwxo)
        value |= S_IRWXO;

    if (mode & deep::posix::open_mode::iroth)
        value |= S_IROTH;

    if (mode & deep::posix::open_mode::iwoth)
        value |= S_IWOTH;

    if (mode & deep::posix::open_mode::ixoth)
        value |= S_IXOTH;

    if (mode & deep::posix::open_mode::isuid)
        value |= S_ISUID;

    if (mode & deep::posix::open_mode::isgid)
        value |= S_ISGID;

    if (mode & deep::posix::open_mode::isvtx)
        value |= S_ISVTX;

    return value;
}

int deep::posix::detail::get_integer_posix_open_flags(const deep::core::flags<deep::posix::open_flag> &flags)
{
    int value = 0;

    if (flags & deep::posix::open_flag::read_only)
        value |= O_RDONLY;

    if (flags & deep::posix::open_flag::write_only)
        value |= O_WRONLY;

    if (flags & deep::posix::open_flag::read_write)
        value |= O_RDWR;

    if (flags & deep::posix::open_flag::append)
        value |= O_APPEND;

    if (flags & deep::posix::open_flag::async)
        value |= O_ASYNC;

    if (flags & deep::posix::open_flag::close_on_exec)
        value |= O_CLOEXEC;

    if (flags & deep::posix::open_flag::create)
        value |= O_CREAT;

    if (flags & deep::posix::open_flag::direct)
        value |= O_DIRECT;

    if (flags & deep::posix::open_flag::directory)
        value |= O_DIRECTORY;

    if (flags & deep::posix::open_flag::data_sync)
        value |= O_DSYNC;

    if (flags & deep::posix::open_flag::excl)
        value |= O_EXCL;

    if (flags & deep::posix::open_flag::large_file)
        value |= O_LARGEFILE;

    if (flags & deep::posix::open_flag::noatime)
        value |= O_NOATIME;

    if (flags & deep::posix::open_flag::no_ctty)
        value |= O_NOCTTY;

    if (flags & deep::posix::open_flag::no_follow)
        value |= O_NOFOLLOW;

    if (flags & deep::posix::open_flag::non_block)
        value |= O_NONBLOCK;

    if (flags & deep::posix::open_flag::ndelay)
        value |= O_NDELAY;

#ifdef DEEP_POSIX_OPEN_FLAG_O_PATH
    if (flags & deep::posix::open_flag::path)
        value |= O_PATH;
#endif

    if (flags & deep::posix::open_flag::sync)
        value |= O_SYNC;

#ifdef DEEP_POSIX_OPEN_FLAG_O_TMPFILE
    if (flags & deep::posix::open_flag::temp_file)
        value |= O_TMPFILE;
#endif

    if (flags & deep::posix::open_flag::truncate)
        value |= O_TRUNC;

    return value;
}
