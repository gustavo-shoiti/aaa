#include "deep/json/detail/save.hpp"
#include "deep/json/status_code.hpp"

namespace  {

deep::core::byte_array converter_value(const deep::json::value &value, deep::core::result::stack &rs);

deep::core::byte_array converter_array(const deep::json::array &array, deep::core::result::stack &rs)
{
    if (array.empty()) {
        rs.assign(deep::json::result_code::valor_invalido_t(), "Array não possui valor.");
        return {};
    }

    deep::core::byte_array a_rei;
    a_rei.push_back('[');

    for(std::size_t index = 0; index < array.size(); index++) {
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

deep::core::byte_array converter_number(const deep::json::number &number, deep::core::result::stack &rs)
{
    if (number.is_llint()) {
        std::string s = std::to_string(number.get_llint());
        return deep::core::byte_array(s.begin(), s.end());
    } else if (number.is_ullint()) {
        std::string s = std::to_string(number.get_ullint());
        return deep::core::byte_array(s.begin(), s.end());
    }

    rs.assign(deep::json::result_code::unsupported_number_value_t());
    return {};
}

deep::core::byte_array converter_object(const deep::json::object &object, deep::core::result::stack &rs)
{
    deep::core::byte_array data;
    data.push_back('{');

    for (auto it = object.begin(); it != object.end(); it++) {
        if (it != object.begin()) {
            data.push_back(',');
        }

        data.push_back('\"');

        std::string member_name = it->get_name();
        data.insert(data.end(), member_name.begin(), member_name.end());

        data.insert(data.end(), "\":");

        deep::core::byte_array member_value = converter_value(it->get_value(), rs);
        if (rs.has_failed())
            return {};

        data.insert(data.end(), member_value.begin(), member_value.end());
    }

    data.push_back('}');
    return data;
}

deep::core::byte_array converter_value(const deep::json::value &value, deep::core::result::stack &rs)
{
    if (value.is_array()) {
        return converter_array(value.as_array(), rs);

    } else if (value.is_bool()) {
        if (value.as_bool().get_bool())
            return deep::core::byte_array("true");
        else
            return deep::core::byte_array("false");

    } else if (value.is_null()) {
        return deep::core::byte_array("null");

    } else if (value.is_number()) {
        return converter_number(value.as_number(), rs);

    } else if (value.is_object()) {
        return converter_object(value.as_object(), rs);

    } else if (value.is_string()) {
        std::string data = "\"" + value.as_string().to_std_string() + "\"";
        return deep::core::byte_array(data.begin(), data.end());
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
