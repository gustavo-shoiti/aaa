#ifndef DEEP_POSIX_ALLOCATION_HPP_INCLUDED
#define DEEP_POSIX_ALLOCATION_HPP_INCLUDED

#include "deep/posix/config.h"
#include "deep/posix/error_code.hpp"

#include "deep/core/expected.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void *, deep::posix::error_code> malloc(std::size_t size);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<void, deep::posix::error_code> free(void * ptr);

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_ALLOCATION_HPP_INCLUDED */
