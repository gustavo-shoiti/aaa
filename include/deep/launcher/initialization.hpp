#ifndef DEEP_LAUNCHER_INITIALIZATION_HPP_INCLUDED
#define DEEP_LAUNCHER_INITIALIZATION_HPP_INCLUDED

#include "deep/launcher/config.hpp"

#include "deep/core/result/status.hpp"

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN

DEEPBASE_LAUNCHER_VISIBILITY_FUNCTION void global_initialize(deep::core::result::status &rs);
DEEPBASE_LAUNCHER_VISIBILITY_FUNCTION void global_finalize() noexcept;
DEEPBASE_LAUNCHER_VISIBILITY_FUNCTION void thread_initialize(deep::core::result::status &rs);
DEEPBASE_LAUNCHER_VISIBILITY_FUNCTION void thread_finalize() noexcept;

DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /* DEEP_LAUNCHER_INITIALIZATION_HPP_INCLUDED */
