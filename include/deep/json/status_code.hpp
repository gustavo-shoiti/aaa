#ifndef DEEP_JSON_STATUSCODE_HPP_INCLUDED
#define DEEP_JSON_STATUSCODE_HPP_INCLUDED

#include "deep/json/config.h"

#include "deep/core/result/stack.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class result_category;

namespace result_code {

using parser_error_t             = deep::core::result::code<deep::json::result_category, 1>;
using unsupported_number_value_t = deep::core::result::code<deep::json::result_category, 2>;
using unsupported_value_type_t   = deep::core::result::code<deep::json::result_category, 3>;

}

class DEEPBASE_JSON_VISIBILITY_CLASS result_category : public deep::core::result::category
{
public:
    ~result_category() override;

    const char * get_name() const noexcept override;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::json::result_code::parser_error_t, const std::string &message, const std::string &offset) const;
    void create(deep::core::result::stack::item &i, deep::json::result_code::unsupported_number_value_t, const std::string &path = {}) const;
    void create(deep::core::result::stack::item &i, deep::json::result_code::unsupported_value_type_t, const std::string &path = {}) const;

    static const result_category &instance() noexcept;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_STATUSCODE_HPP_INCLUDED */
