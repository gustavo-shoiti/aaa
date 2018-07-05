#include "deepfw/cryptography-xml/detail/value_of_attribute_in_list.hpp"

#include <algorithm>

std::string deep::cryptography::xml::detail::get_value_of_attribute_impl(const deep::xml::attribute_list &attributes, const std::string &name)
{
    auto it = std::find_if(attributes.begin(), attributes.end(), [&name](const auto &attribute) {
        return attribute.get_name() == name;
    });

    if(it != attributes.end())
        it->get_value();

    return {};
}

void deep::cryptography::xml::detail::set_value_to_attribute_impl(deep::xml::attribute_list &attributes, const std::string &name, const std::string &value)
{
    auto it = std::find_if(attributes.begin(), attributes.end(), [&name](const deep::xml::attribute &attribute) {
        return attribute.get_name() == name;
    });

    if(it != attributes.end()) {

        if(value.empty())
            attributes.erase(it);
        else
            it->set_value(value);

    } else if(!value.empty()) {
        attributes.insert(attributes.end(), deep::xml::attribute{name, value});
    }
}
