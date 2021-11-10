#ifndef DEEP_LOG_INITIALIZATION_HPP_INCLUDED
#define DEEP_LOG_INITIALIZATION_HPP_INCLUDED

#include "config.h"
#include "writer.hpp"

#include "deep/core/result/stack.hpp"
#include "deep/core/string_converter.hpp"

#include <set>

namespace deep {
namespace log {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_LOG_VISIBILITY_ENUM backend : int
{
    console,
    journald,
    syslog
};

DEEPBASE_LOG_VISIBILITY_FUNCTION bool set_backend(deep::log::backend bke, bool active, deep::core::result::stack &rs);
[[deprecated]] DEEPBASE_LOG_VISIBILITY_FUNCTION bool set_backend(const std::vector<deep::log::backend> &bke, bool active, deep::core::result::stack &rs);
DEEPBASE_LOG_VISIBILITY_FUNCTION bool set_backend(const std::set<deep::log::backend> &bke, bool active, deep::core::result::stack &rs);
DEEPBASE_LOG_VISIBILITY_FUNCTION void set_rules(const std::string &name, const deep::log::rules &r);

DEEPBASE_VERSIONNAMESPACE_END
} /* log */

namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct DEEPBASE_LOG_VISIBILITY_CLASS chars_converter<deep::log::backend>
{
    deep::core::converter_status make_chars(char *buffer, std::size_t &buffer_size, deep::log::backend b);
};

template <> struct DEEPBASE_LOG_VISIBILITY_CLASS value_converter<deep::log::backend>
{
    deep::core::converter_status make_value(deep::log::backend &b, const char *str, std::size_t size);
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_LOG_INITIALIZATION_HPP_INCLUDED */
