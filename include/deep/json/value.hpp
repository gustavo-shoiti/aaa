#ifndef DEEP_JSON_VALUE_HPP_INCLUDED
#define DEEP_JSON_VALUE_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/core/pimpl.hpp"
#include "deep/core/result/stack.hpp"

#include "deep/json/null.hpp"
#include "deep/json/boolean.hpp"
#include "deep/json/array.hpp"
#include "deep/json/number.hpp"
#include "deep/json/string.hpp"
#include "deep/json/object.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_JSON_VISIBILITY_CLASS value
{
public:
    value();
    value(value &&other);
    value(const value &other);
    ~value();

    value(const deep::json::null   &null);
    value(const deep::json::boolean &boolean);
    value(const deep::json::string &string);
    value(const deep::json::array  &array);
    value(const deep::json::object &object);
    value(const deep::json::number &number);

    bool is_array() const;
    deep::json::array & as_array() &;
    const deep::json::array & as_array() const &;
    deep::json::array && as_array() &&;
    const deep::json::array && as_array() const &&;
    deep::json::array get_array(deep::core::result::stack &rs) const;

    bool is_bool() const;
    deep::json::boolean & as_bool() &;
    const deep::json::boolean & as_bool() const &;
    deep::json::boolean && as_bool() &&;
    const deep::json::boolean && as_bool() const &&;
    deep::json::boolean get_bool(deep::core::result::stack &rs) const;

    bool is_null() const;
    deep::json::null & as_null() &;
    const deep::json::null & as_null() const &;
    deep::json::null && as_null() &&;
    const deep::json::null && as_null() const &&;
    deep::json::null get_null(deep::core::result::stack &rs) const;

    bool is_number() const;
    deep::json::number & as_number() &;
    const deep::json::number & as_number() const &;
    deep::json::number && as_number() &&;
    const deep::json::number && as_number() const &&;
    deep::json::number get_number(deep::core::result::stack &rs) const;

    bool is_object() const;
    deep::json::object & as_object() &;
    const deep::json::object & as_object() const &;
    deep::json::object && as_object() &&;
    const deep::json::object && as_object() const &&;
    deep::json::object get_object(deep::core::result::stack &rs) const;

    bool is_string() const;
    deep::json::string & as_string() &;
    const deep::json::string & as_string() const &;
    deep::json::string && as_string() &&;
    const deep::json::string && as_string() const &&;
    deep::json::string get_string(deep::core::result::stack &rs) const;

    value& operator=(const value &other);
    value& operator=(value &&other);

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_VALUE_HPP_INCLUDED */
