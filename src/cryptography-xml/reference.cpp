#include "deepfw/cryptography-xml/reference.hpp"

#include "deepfw/cryptography-xml/detail/value_of_attribute_in_list.hpp"

namespace  {

struct DEEP_CRYPTOGRAPHY_XMLLIBRARY_PRIVATE reference_data
{
    deep::cryptography::xml::method::digest digest_method_;
    std::vector<deep::cryptography::xml::method::transform> transforms_;

    /* attributes */
    deep::xml::attribute_list attributes_;
};

static const char * ATTRIBUTE_ID_NAME = "Id";
static const char * ATTRIBUTE_URI_NAME = "URI";
static const char * ATTRIBUTE_TYPE_NAME = "Type";

}

DEEPFW_DEFINE_PIMPL(deep::cryptography::xml::reference, reference_data)

deep::cryptography::xml::reference::reference(const deep::cryptography::xml::method::digest &digest_method)
{
    deepfw::core::pimpl::construct_data(this, digest_method,  std::vector<deep::cryptography::xml::method::transform>{},  deep::xml::attribute_list{});
}

deep::cryptography::xml::reference::reference(const reference &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::xml::reference::reference(reference &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::xml::reference::~reference()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::cryptography::xml::reference::set_id(const std::string &id)
{
    DEEPFW_D(this);
    deep::cryptography::xml::detail::set_value_to_attribute_impl(d.attributes_, ATTRIBUTE_ID_NAME, id);
}

std::string deep::cryptography::xml::reference::get_id() const
{
    DEEPFW_D(this);
    return deep::cryptography::xml::detail::get_value_of_attribute_impl(d.attributes_, ATTRIBUTE_ID_NAME);
}

void deep::cryptography::xml::reference::set_uri(const std::string &uri)
{
    DEEPFW_D(this);
    deep::cryptography::xml::detail::set_value_to_attribute_impl(d.attributes_, ATTRIBUTE_URI_NAME, uri);
}

std::string deep::cryptography::xml::reference::get_uri() const
{
    DEEPFW_D(this);
    return deep::cryptography::xml::detail::get_value_of_attribute_impl(d.attributes_, ATTRIBUTE_URI_NAME);
}

void deep::cryptography::xml::reference::set_type(const std::string &type)
{
    DEEPFW_D(this);
    deep::cryptography::xml::detail::set_value_to_attribute_impl(d.attributes_, ATTRIBUTE_TYPE_NAME, type);
}

std::string deep::cryptography::xml::reference::get_type() const
{
    DEEPFW_D(this);
    return deep::cryptography::xml::detail::get_value_of_attribute_impl(d.attributes_, ATTRIBUTE_TYPE_NAME);
}

void deep::cryptography::xml::reference::add_transform(const deep::cryptography::xml::method::transform &method)
{
    DEEPFW_D(this);
    d.transforms_.insert(d.transforms_.end(), method);
}

std::vector<deep::cryptography::xml::method::transform> deep::cryptography::xml::reference::get_transforms() const
{
    DEEPFW_D(this);
    return d.transforms_;
}

void deep::cryptography::xml::reference::set_digest_method(const deep::cryptography::xml::method::digest &method)
{
    DEEPFW_D(this);
    d.digest_method_ = method;
}

deep::cryptography::xml::method::digest deep::cryptography::xml::reference::get_digest_method() const
{
    DEEPFW_D(this);
    return d.digest_method_;
}

deep::xml::element deep::cryptography::xml::reference::get_element_template() const
{
    DEEPFW_D(this);

    deep::xml::element reference{"Reference"};

    for(auto &attr : d.attributes_)
        reference.append_attribute(attr);

    deep::xml::element &transforms = reference.create_element_child("Transforms");

    for(auto &transform_method : d.transforms_) {
        deep::xml::element &transform = transforms.create_element_child("Transform");
        transform.append_attribute(deep::xml::attribute{"Algorithm", transform_method.get_identifier()});
    }

    deep::xml::element &digest_method = reference.create_element_child("DigestMethod");
    digest_method.append_attribute(deep::xml::attribute{"Algorithm", d.digest_method_.get_identifier()});

    reference.create_element_child("DigestValue");

    return reference;
}

deep::cryptography::xml::reference& deep::cryptography::xml::reference::operator=(const reference &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::cryptography::xml::reference& deep::cryptography::xml::reference::operator=(reference &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
