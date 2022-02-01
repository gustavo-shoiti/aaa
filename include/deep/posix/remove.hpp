#ifndef DEEP_POSIX_REMOVE_HPP_INCLUDED
#define DEEP_POSIX_REMOVE_HPP_INCLUDED

#include "deep/posix/config.h"
#include "deep/posix/error_code.hpp"

#include "deep/core/expected.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> remove(const char *);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> unlink(const char *);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> rmdir(const char *);

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_REMOVE_HPP_INCLUDED */
