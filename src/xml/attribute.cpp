#include "deepfw/xml/attribute.hpp"
#include "deepfw/xml/namespace_id.hpp"

#include "deepfw/core/optional.hpp"

struct DEEP_XMLLIBRARY_PRIVATE deep::xml::attribute::data
{
    std::string name_;
    std::string value_;
    deepfw::core::optional<deep::xml::namespace_id> namespace_;
};

deep::xml::attribute::attribute(const std::string &name, const std::string &value)
{
    this->impl_->name_ = name;
    this->impl_->value_ = value;
}

deep::xml::attribute::attribute(const std::string &name, const std::string &value, const deep::xml::namespace_id &ns)
    : attribute(name, value)
{
    this->impl_->namespace_ = ns;
}

deep::xml::attribute::attribute(const deep::xml::attribute &) = default;
deep::xml::attribute::~attribute() = default;


void deep::xml::attribute::set_name(const std::string &name)
{
    this->impl_->name_ = name;
}

std::string deep::xml::attribute::get_name() const
{
    return this->impl_->name_;
}

void deep::xml::attribute::set_value(const std::string &value)
{
    this->impl_->value_ = value;
}

std::string deep::xml::attribute::get_value() const
{
    return this->impl_->value_;
}

void deep::xml::attribute::set_namespace(const deep::xml::namespace_id &ns)
{
    this->impl_->namespace_ = ns;
}

deep::xml::namespace_id *deep::xml::attribute::get_namespace()
{
    if(this->impl_->namespace_.has_value())
        return &this->impl_->namespace_.value();

    return nullptr;
}

const deep::xml::namespace_id *deep::xml::attribute::get_namespace() const
{
    if(this->impl_->namespace_.has_value())
        return &this->impl_->namespace_.value();

    return nullptr;
}

deep::xml::attribute &deep::xml::attribute::operator=(const deep::xml::attribute &) = default;
