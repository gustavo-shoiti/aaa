#include "deepfw/cryptography-xml/object.hpp"

#include "deepfw/cryptography-xml/detail/value_of_attribute_in_list.hpp"

namespace {

struct DEEP_CRYPTOGRAPHY_XMLLIBRARY_PRIVATE object_data
{
    deep::xml::attribute_list attributes_;
};

static const char * ATTRIBUTE_ID_NAME = "Id";
static const char * ATTRIBUTE_MIME_TYPE_NAME = "MimeType";
static const char * ATTRIBUTE_ENCODING_NAME = "Encoding";

}

DEEPFW_DEFINE_PIMPL(deep::cryptography::xml::object, object_data)

deep::cryptography::xml::object::object()
{
    deepfw::core::pimpl::construct_data(this);
}

deep::cryptography::xml::object::object(const object &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::xml::object::object(object &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::xml::object::~object()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::cryptography::xml::object::set_id(const std::string &id)
{
    DEEPFW_D(this);
    deep::cryptography::xml::detail::set_value_to_attribute_impl(d.attributes_, ATTRIBUTE_ID_NAME, id);
}

std::string deep::cryptography::xml::object::get_id() const
{
    DEEPFW_D(this);
    return deep::cryptography::xml::detail::get_value_of_attribute_impl(d.attributes_, ATTRIBUTE_ID_NAME);
}

void deep::cryptography::xml::object::set_mime_type(const std::string &mime_type)
{
    DEEPFW_D(this);
    deep::cryptography::xml::detail::set_value_to_attribute_impl(d.attributes_, ATTRIBUTE_MIME_TYPE_NAME, mime_type);
}

std::string deep::cryptography::xml::object::get_mime_type() const
{
    DEEPFW_D(this);
    return deep::cryptography::xml::detail::get_value_of_attribute_impl(d.attributes_, ATTRIBUTE_MIME_TYPE_NAME);
}

void deep::cryptography::xml::object::set_encoding(const std::string &encoding)
{
    DEEPFW_D(this);
    deep::cryptography::xml::detail::set_value_to_attribute_impl(d.attributes_, ATTRIBUTE_ENCODING_NAME, encoding);
}

std::string deep::cryptography::xml::object::get_encoding() const
{
    DEEPFW_D(this);
    return deep::cryptography::xml::detail::get_value_of_attribute_impl(d.attributes_, ATTRIBUTE_ENCODING_NAME);
}

deep::xml::element deep::cryptography::xml::object::get_element_template() const
{
    DEEPFW_D(this);

    deep::xml::element object{"Object"};

    for(const auto &a : d.attributes_)
        object.append_attribute(a);

    /* TODO */

    return object;
}

deep::cryptography::xml::object& deep::cryptography::xml::object::operator=(const deep::cryptography::xml::object &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::cryptography::xml::object& deep::cryptography::xml::object::operator=(deep::cryptography::xml::object &&other)
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
