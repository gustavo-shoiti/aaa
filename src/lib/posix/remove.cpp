#include "deep/posix/remove.hpp"

#include <cstdio>

#include <unistd.h>

deep::core::expected<void, deep::posix::error_code> deep::posix::remove(const char *path)
{
    if (::remove(path) == -1)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

deep::core::expected<void, deep::posix::error_code> deep::posix::unlink(const char *path)
{
    if (::unlink(path) == -1)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}

deep::core::expected<void, deep::posix::error_code> deep::posix::rmdir(const char *path)
{
    if (::rmdir(path) == -1)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}
