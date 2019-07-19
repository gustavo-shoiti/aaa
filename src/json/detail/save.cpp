#include "deep/json/detail/save.hpp"
#include "deep/json/status_code.hpp"
#include "deep/json/array.hpp"
#include "deep/json/boolean.hpp"
#include "deep/json/number.hpp"
#include "deep/json/object.hpp"
#include "deep/json/string.hpp"

namespace  {

deep::core::byte_array deepjson_save_value(const deep::json::value &value, deep::core::result::stack &rs);

deep::core::byte_array deepjson_save_array(const deep::json::array &array, deep::core::result::stack &rs)
{
    deep::core::byte_array a_rei;

    a_rei.push_back('[');

    for(std::size_t index = 0; index < array.size(); index++) {
        if (index > 0)
            a_rei.push_back(',');

        deep::core::byte_array data = deepjson_save_value(array[index], rs);

        if (rs.has_failed())
            return {};

        a_rei.append(data);
    }

    a_rei.push_back(']');

    return a_rei;
}

deep::core::byte_array deepjson_save_boolean(const deep::json::boolean &b)
{
    if(b)
        return "true";

    return "false";
}

deep::core::byte_array deepjson_save_number(const deep::json::number &number, deep::core::result::stack &rs)
{
    if(number.is_llint()) {
        std::string s = std::to_string(number.get_llint());
        return deep::core::byte_array(s.begin(), s.end());
    } else if(number.is_ullint()) {
        std::string s = std::to_string(number.get_ullint());
        return deep::core::byte_array(s.begin(), s.end());
    }

    rs.assign(deep::json::result_code::unsupported_number_value_t());
    return {};
}

deep::core::byte_array deepjson_save_object(const deep::json::object &object, deep::core::result::stack &rs)
{
    deep::core::byte_array data;

    data.push_back('{');

    for(auto it = object.begin(); it != object.end(); it++) {
        if (it != object.begin())
            data.push_back(',');

        data.push_back('\"');

        std::string member_name = it->get_name();

        data.append(member_name.begin(), member_name.end());
        data.append("\":");

        deep::core::byte_array member_value = deepjson_save_value(it->get_value(), rs);

        if(rs.has_failed())
            return {};

        data.append(member_value);
    }

    data.push_back('}');

    return data;
}

deep::core::byte_array deepjson_save_string(const deep::json::string &str)
{
    deep::core::byte_array data(1, '"');

    data.append(str.data(), str.length());
    data.push_back('"');

    return data;
}

deep::core::byte_array deepjson_save_value(const deep::json::value &value, deep::core::result::stack &rs)
{
    if (value.is_array()) {
        return deepjson_save_array(value.to_array(), rs);
    } else if (value.is_boolean()) {
        return deepjson_save_boolean(value.to_boolean());
    } else if (value.is_null()) {
        return "null";
    } else if (value.is_number()) {
        return deepjson_save_number(value.to_number(), rs);
    } else if (value.is_object()) {
        return deepjson_save_object(value.to_object(), rs);
    } else if (value.is_string()) {
        return deepjson_save_string(value.to_string());
    }

    rs.assign(deep::json::result_code::unsupported_value_type_t());
    return {};
}

}

deep::core::byte_array deep::json::detail::save_document(const deep::json::document &document, deep::core::result::stack &rs)
{
    deep::core::byte_array data = deepjson_save_value(document.get_value(), rs);

    if (rs.has_failed())
        return {};

    return data;
}
