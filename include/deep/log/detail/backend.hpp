#ifndef DEEP_LOG_DETAIL_BACKEND_HPP_INCLUDED
#define DEEP_LOG_DETAIL_BACKEND_HPP_INCLUDED

#include "deep/log/config.hpp"
#include "deep/log/initialization.hpp"

#include "deep/core/result/stack.hpp"

#include <atomic>

namespace deep {
namespace log {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct DEEPBASE_LOG_VISIBILITY_HIDDEN backend_spec
{
    deep::log::backend backend_;
    std::atomic_bool active_;
    std::unique_ptr<deep::log::detail::backend_logger> (*create_log)(const deep::log::category &cat, const deep::log::level &, deep::core::string_view);
};

DEEPBASE_LOG_VISIBILITY_HIDDEN deep::log::detail::backend_spec *get_backend_array_pointer();
DEEPBASE_LOG_VISIBILITY_HIDDEN std::size_t get_backend_array_range();

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* log */
} /* deep */

#endif /* DEEP_LOG_DETAIL_BACKEND_HPP_INCLUDED */
