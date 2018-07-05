#include "deepfw/xml/attribute.hpp"
#include "deepfw/xml/element.hpp"

namespace {

struct DEEP_XMLLIBRARY_PRIVATE attribute_data
{
    std::string name_;
    std::string value_;
    const deep::xml::namespace_id * associated_namespace_;
    const deep::xml::element * parent_;
};

}

DEEPFW_DEFINE_PIMPL(deep::xml::attribute, attribute_data)

deep::xml::attribute::attribute(const std::string &name, const std::string &value)
{
    deepfw::core::pimpl::construct_data(this, name, value, nullptr, nullptr);
}

deep::xml::attribute::attribute(const attribute &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::xml::attribute::attribute(attribute &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::xml::attribute::~attribute()
{
    deepfw::core::pimpl::destruct_data(this);
}

deep::xml::attribute::attribute(attribute &&other, const deep::xml::element * parent)
{
    deepfw::core::pimpl::move_construct_data(this, &other).parent_ = parent;
}

deep::xml::attribute::attribute(const attribute &other, const deep::xml::element * parent)
{
    deepfw::core::pimpl::copy_construct_data(this, &other).parent_ = parent;
}

deep::xml::attribute::attribute(const deep::xml::element * parent, const std::string &name, const std::string &value, deep::xml::namespace_list::const_iterator namespace_id)
{
    deepfw::core::pimpl::construct_data(this, name, value, &(*namespace_id), parent);
}

deep::xml::attribute::attribute(const deep::xml::element * parent, const std::string &name, const std::string &value)
{
    deepfw::core::pimpl::construct_data(this, name, value, nullptr, parent);
}

void deep::xml::attribute::set_associated_namespace(const deep::xml::namespace_id * namespace_id)
{
    DEEPFW_D(this);
    d.associated_namespace_ = namespace_id;
}

void deep::xml::attribute::set_associated_namespace(const std::string &prefix)
{
    DEEPFW_D(this);
    d.associated_namespace_ = d.parent_->find_visible_namespace(prefix);
}

void deep::xml::attribute::set_associated_namespace(const deep::xml::namespace_list::const_iterator &namespace_id)
{
    DEEPFW_D(this);
    d.associated_namespace_ = &(*namespace_id);
}

const deep::xml::namespace_id * deep::xml::attribute::get_associated_namespace() const
{
    DEEPFW_D(this);
    return d.associated_namespace_;
}

bool deep::xml::attribute::is_id() const
{
    DEEPFW_D(this);
    return d.name_ == "Id";
}

void deep::xml::attribute::set_name(const std::string &name)
{
    DEEPFW_D(this);
    d.name_ = name;
}

std::string deep::xml::attribute::get_name() const
{
    DEEPFW_D(this);
    return d.name_;
}

void deep::xml::attribute::set_value(const std::string &value)
{
    DEEPFW_D(this);
    d.value_ = value;
}

std::string deep::xml::attribute::get_value() const
{
    DEEPFW_D(this);
    return d.value_;
}

//void deep::xml::attribute::set_parent(deep::xml::element * parent)
//{
//    DEEPFW_D(this);
//    d.parent_ = parent;
//}

//const deep::xml::element * deep::xml::attribute::get_parent() const
//{
//    DEEPFW_D(this);
//    return d.parent_;
//}

deep::xml::attribute& deep::xml::attribute::operator=(const deep::xml::attribute &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::xml::attribute& deep::xml::attribute::operator=(deep::xml::attribute &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
