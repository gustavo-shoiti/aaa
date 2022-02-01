#ifndef DEEP_POSIX_ACCESS_HPP_INCLUDED
#define DEEP_POSIX_ACCESS_HPP_INCLUDED

#include "deep/posix/config.h"
#include "deep/posix/error_code.hpp"

#include "deep/core/expected.hpp"
#include "deep/core/flags.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_POSIX_VISIBILITY_ENUM access_type
{
    exist   = 0x01,
    read    = 0x02,
    write   = 0x04,
    execute = 0x08
};

DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> access(const char * path, const deep::core::flags<deep::posix::access_type> &flags);

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct is_flag<deep::posix::access_type> : std::true_type {};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_POSIX_ACCESS_HPP_INCLUDED */
