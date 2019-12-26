#include "deep/json/detail/save.hpp"
#include "deep/json/status_code.hpp"
#include "deep/json/array.hpp"
#include "deep/json/boolean.hpp"
#include "deep/json/number.hpp"
#include "deep/json/object.hpp"

namespace  {

deep::core::byte_array converter_value(const deep::json::value &value, deep::core::result::stack &rs);

deep::core::byte_array converter_number(const deep::json::number &number, deep::core::result::stack &rs)
{
    auto s = std::to_string(number.get_integer());

    return deep::core::byte_array(s.begin(), s.end());
}

deep::core::byte_array converter_string(const deep::json::string &str)
{
    /* FIXME: escrever as strings corretamente (https://tools.ietf.org/html/rfc8259#section-7) */

    deep::core::byte_array s;

    s.append("\"");
    s.append(str.get_data(), str.get_length());
    s.append("\"");

    return s;
}

deep::core::byte_array converter_array(const deep::json::array &array, deep::core::result::stack &rs)
{
    deep::core::byte_array a_rei;
    a_rei.push_back('[');

    for(std::size_t index = 0; index < array.get_size(); index++) {
        if (index > 0) {
            a_rei.push_back(',');
        }

        deep::core::byte_array data = converter_value(array[index], rs);
        if (rs.has_failed())
            return {};

        a_rei.insert(a_rei.end(), data.begin(), data.end());
    }

    a_rei.push_back(']');
    return a_rei;
}

deep::core::byte_array converter_object(const deep::json::object &object, deep::core::result::stack &rs)
{
    deep::core::byte_array data;

    for(auto &m : object) {
        if(data.empty())
            data.append("{");
        else
            data.append(",");

        data.append(converter_string(m.get_name()));
        data.append(":");

        deep::core::byte_array member_value = converter_value(m.get_value(), rs);

        if (rs.has_failed())
            return {};

        data.append(member_value);
    }

    if(data.empty())
        data = "{}";
    else
        data.append("}");

    return data;
}

deep::core::byte_array converter_value(const deep::json::value &value, deep::core::result::stack &rs)
{
    switch(value.get_type()) {
    case deep::json::value_type::null:
        return "null";

    case deep::json::value_type::boolean:
        return value.to_boolean() ? "true" : "false";

    case deep::json::value_type::number:
        return converter_number(value.to_number(), rs);

    case deep::json::value_type::string:
        return converter_string(value.to_string());

    case deep::json::value_type::array:
        return converter_array(value.to_array(), rs);

    case deep::json::value_type::object:
        return converter_object(value.to_object(), rs);
    }

    rs.assign(deep::json::result_code::unsupported_value_type_t());
    return {};
}

}

deep::core::byte_array deep::json::detail::save_document(const deep::json::document &document, deep::core::result::stack &rs)
{
    deep::core::byte_array data;
    data = converter_value(document.get_value(), rs);
    if (rs.has_failed())
        return {};


    return data;
}
