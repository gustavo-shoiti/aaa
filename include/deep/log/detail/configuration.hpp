#ifndef DEEP_LOG_DETAIL_CONFIGURATION_HPP_INCLUDED
#define DEEP_LOG_DETAIL_CONFIGURATION_HPP_INCLUDED

#include "deep/log/config.hpp"

#include "deep/log/category.hpp"

#include <unordered_map>

namespace deep {
namespace log {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class DEEPBASE_LOG_VISIBILITY_HIDDEN configuration
{
public:
    static configuration &get_instance();

    ~configuration();

    void set(const std::string &name, const deep::log::rules &r);

    deep::log::rules get_rule(const std::string &name);

private:
    configuration();

    std::unordered_map<std::string, deep::log::rules> rules_;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* log */
} /* deep */

#endif /* DEEP_LOG_DETAIL_CONFIGURATION_HPP_INCLUDED */
