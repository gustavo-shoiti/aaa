#ifndef DEEP_JSON_STATUSCODE_HPP_INCLUDED
#define DEEP_JSON_STATUSCODE_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/result/stack.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class result_category;

namespace result_code {

using valor_invalido_t           = deep::core::result::code<deep::json::result_category, 1>;
using parser_error_t             = deep::core::result::code<deep::json::result_category, 2>;
using json_invalido_t            = deep::core::result::code<deep::json::result_category, 3>;
using erro_interno_t             = deep::core::result::code<deep::json::result_category, 4>;
using required_value_type_t      = deep::core::result::code<deep::json::result_category, 5>;
using unsupported_number_value_t = deep::core::result::code<deep::json::result_category, 6>;
using unsupported_value_type_t   = deep::core::result::code<deep::json::result_category, 7>;

}

class DEEPBASE_JSON_VISIBILITY_CLASS result_category : public deep::core::result::category
{
public:
    ~result_category() override;

    const char * get_name() const noexcept override;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::json::result_code::valor_invalido_t, const std::string &path = nullptr) const;
    void create(deep::core::result::stack::item &i, deep::json::result_code::parser_error_t, const std::string &message, const std::string &offset) const;
    void create(deep::core::result::stack::item &i, deep::json::result_code::json_invalido_t, const std::string &path = nullptr) const;
    void create(deep::core::result::stack::item &i, deep::json::result_code::erro_interno_t, const std::string &path = nullptr) const;
    void create(deep::core::result::stack::item &i, deep::json::result_code::required_value_type_t, const std::string &tipo_requisitado, const std::string &tipo_atual) const;
    void create(deep::core::result::stack::item &i, deep::json::result_code::unsupported_number_value_t, const std::string &path = nullptr) const;
    void create(deep::core::result::stack::item &i, deep::json::result_code::unsupported_value_type_t, const std::string &path = nullptr) const;

    static const result_category &instance() noexcept;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_STATUSCODE_HPP_INCLUDED */
