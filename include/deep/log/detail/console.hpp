#ifndef DEEP_LOG_DETAIL_CONSOLE_HPP_INCLUDED
#define DEEP_LOG_DETAIL_CONSOLE_HPP_INCLUDED

#include "deep/log/config.hpp"
#include "deep/log/writer.hpp"

#include "deep/core/result/stack.hpp"

namespace deep {
namespace log {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace console {

DEEPBASE_LOG_VISIBILITY_HIDDEN std::unique_ptr<deep::log::detail::backend_logger> create_log(const deep::log::category &cat, const deep::log::level &level, deep::core::string_view message);

} /* console */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* log */
} /* deep */

#endif /* DEEP_LOG_DETAIL_CONSOLE_HPP_INCLUDED */
