#include "deepfw/xml/canonicalization_parameter.hpp"

#include <vector>
#include <map>
#include <algorithm>

namespace {

typedef std::pair<deep::xml::canonicalization_parameter::type, std::map<std::string, std::string>> canonicalization_parameter_data;

}

DEEPFW_DEFINE_PIMPL(deep::xml::canonicalization_parameter, canonicalization_parameter_data)

deep::xml::canonicalization_parameter::canonicalization_parameter(deep::xml::canonicalization_parameter::type parameter, const std::map<std::string, std::string> &arguments)
{
    deepfw::core::pimpl::construct_data(this, canonicalization_parameter_data{parameter, arguments});
}

deep::xml::canonicalization_parameter::canonicalization_parameter(const canonicalization_parameter &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::xml::canonicalization_parameter::canonicalization_parameter(canonicalization_parameter &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::xml::canonicalization_parameter::~canonicalization_parameter()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::xml::canonicalization_parameter::add_argument(const std::string &key, const std::string &value)
{
    DEEPFW_D(this);
    d.second.insert(d.second.end(), {key, value});
}

std::string deep::xml::canonicalization_parameter::get_value(const std::string &key)
{
    DEEPFW_D(this);
    auto it = d.second.find(key);

    if(it != d.second.end())
        return it->second;

    return {};
}

bool deep::xml::canonicalization_parameter::has_argument(const std::string &key) const
{
    DEEPFW_D(this);
    return d.second.find(key) != d.second.end();
}

deep::xml::canonicalization_parameter::type deep::xml::canonicalization_parameter::get_type() const
{
    DEEPFW_D(this);
    return d.first;
}

deep::xml::canonicalization_parameter& deep::xml::canonicalization_parameter::operator=(const canonicalization_parameter &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
    return * this;
}

deep::xml::canonicalization_parameter& deep::xml::canonicalization_parameter::operator=(canonicalization_parameter &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
    return * this;
}
