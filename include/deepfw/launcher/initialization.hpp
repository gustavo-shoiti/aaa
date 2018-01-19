#ifndef __DEEPW_LAUNCHER_INITIALIZATION_HPP_INCLUDED
#define __DEEPW_LAUNCHER_INITIALIZATION_HPP_INCLUDED

#include "deepfw/launcher/detail/config.hpp"

#include "deepfw/core/result_status.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace launcher {

DEEPFW_LAUNCHERLIBRARY_PUBLIC void global_initialize(deepfw::core::result_status &rs);
DEEPFW_LAUNCHERLIBRARY_PUBLIC void global_finalize() noexcept;
DEEPFW_LAUNCHERLIBRARY_PUBLIC void thread_initialize(deepfw::core::result_status &rs);
DEEPFW_LAUNCHERLIBRARY_PUBLIC void thread_finalize() noexcept;

} /* launcher */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPW_LAUNCHER_INITIALIZATION_HPP_INCLUDED */
