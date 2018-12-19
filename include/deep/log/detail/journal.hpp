#ifndef DEEP_LOG_DETAIL_JOURNAL_HPP_INCLUDED
#define DEEP_LOG_DETAIL_JOURNAL_HPP_INCLUDED

#include "deep/log/config.hpp"
#include "deep/log/writer.hpp"

#include "deep/core/result/stack.hpp"

namespace deep {
namespace log {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace journal {

DEEPBASE_LOG_VISIBILITY_HIDDEN void initialize(deep::core::result::stack &rs);
DEEPBASE_LOG_VISIBILITY_HIDDEN std::unique_ptr<deep::log::detail::backend_logger> create_log(const deep::log::category &cat, const deep::log::level &level, const char *message, std::size_t message_size);
DEEPBASE_LOG_VISIBILITY_HIDDEN void finalize();

//bool DEEPBASE_LOG_VISIBILITY_HIDDEN write(const char *message, deep::log::level level, deep::log::detail::arg_ctx *args, std::size_t size);
//bool DEEPBASE_LOG_VISIBILITY_HIDDEN write(const char *message, deep::log::level level, const std::vector<deep::log::detail::arg_ctx> &args, std::size_t size);

} /* journal */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* log */
} /* deep */

#endif /* DEEP_LOG_DETAIL_JOURNAL_HPP_INCLUDED */
