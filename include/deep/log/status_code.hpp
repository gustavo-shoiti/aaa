#ifndef DEEP_LOG_STATUSCODE_HPP_INCLUDED
#define DEEP_LOG_STATUSCODE_HPP_INCLUDED

#include "config.hpp"

#include "deep/core/result/stack.hpp"

namespace deep {
namespace log {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class result_category;

namespace result_code {

using set_backend_error_t = deep::core::result::code<deep::log::result_category, 1>;
using backend_type_error_t = deep::core::result::code<deep::log::result_category, 2>;

} /* result_code */

class DEEPBASE_LOG_VISIBILITY_CLASS result_category: public deep::core::result::category
{
public:
    ~result_category() override;

    const char *get_name() const noexcept override;
    const char *get_message(deep::core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::log::result_code::set_backend_error_t, const std::string &backend, bool state) const;
    void create(deep::core::result::stack::item &i, deep::log::result_code::backend_type_error_t, const std::string &backend) const;

    static const result_category &instance() noexcept;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* log */
} /* deep */

#endif /* DEEP_LOG_STATUSCODE_HPP_INCLUDED */
