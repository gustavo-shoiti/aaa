#ifndef DEEP_LOG_INITIALIZATION_HPP_INCLUDED
#define DEEP_LOG_INITIALIZATION_HPP_INCLUDED

#include "config.hpp"
#include "writer.hpp"

#include "deep/core/result/stack.hpp"

#include <vector>

namespace deep {
namespace log {
DEEPBASE_VERSIONNAMESPACE_BEGIN

namespace detail {

struct DEEPBASE_LOG_VISIBILITY_HIDDEN backend
{
    const char *name_;
    void (*initialize)(deep::core::result::stack &);
    std::unique_ptr<deep::log::detail::backend_logger> (*create_log)(const deep::log::category &cat, const deep::log::level &, const char *, std::size_t);
    void (*finalize)();
};

DEEPBASE_LOG_VISIBILITY_HIDDEN std::vector<deep::log::detail::backend *> &get_active_backend();

} /* detail */

DEEPBASE_LOG_VISIBILITY_FUNCTION bool is_backend_available(const std::string &name);

DEEPBASE_LOG_VISIBILITY_FUNCTION void initialize(const std::vector<std::string> &backend_list, deep::core::result::stack &rs);
DEEPBASE_LOG_VISIBILITY_FUNCTION void set_rules(const std::string &name, const deep::log::rules &r);
DEEPBASE_LOG_VISIBILITY_FUNCTION void finalize();

DEEPBASE_VERSIONNAMESPACE_END
} /* log */
} /* deep */

#endif /* DEEP_LOG_INITIALIZATION_HPP_INCLUDED */
