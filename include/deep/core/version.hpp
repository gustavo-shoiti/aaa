#ifndef DEEP_CORE_VERSION_HPP_INCLUDED
#define DEEP_CORE_VERSION_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/version_info.h"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

DEEPBASE_CORE_VISIBILITY_FUNCTION unsigned long int get_version_number() noexcept;
DEEPBASE_CORE_VISIBILITY_FUNCTION const char *get_version_string() noexcept;

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_VERSION_HPP_INCLUDED */
