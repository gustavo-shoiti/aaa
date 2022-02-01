#include "deep/posix/access.hpp"

#include <unistd.h>

namespace {

int get_posix_flags(const deep::core::flags<deep::posix::access_type> &flags)
{
    int value = 0;

    if (flags & deep::posix::access_type::exist)
        value |= F_OK;

    if (flags & deep::posix::access_type::read)
        value |= R_OK;

    if (flags & deep::posix::access_type::write)
        value |= W_OK;

    if (flags & deep::posix::access_type::execute)
        value |= X_OK;

    return value;
}

}

deep::core::expected<void, deep::posix::error_code> deep::posix::access(const char * path, const deep::core::flags<deep::posix::access_type> &flags)
{
    int result = ::access(path, get_posix_flags(flags));
    if (result == -1)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return {};
}
