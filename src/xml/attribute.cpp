#include "deepfw/xml/attribute.hpp"

deepfw::xml::attribute::attribute(const std::string &name, const std::string &value)
    : name_(name), value_(value)
{
}

std::string deepfw::xml::attribute::get_name() const
{
    return this->name_;
}

void deepfw::xml::attribute::set_name(const std::string &name)
{
    this->name_ = name;
}

std::string deepfw::xml::attribute::get_value() const
{
    return this->value_;
}

void deepfw::xml::attribute::set_value(const std::string &value)
{
    this->value_ = value;
}
