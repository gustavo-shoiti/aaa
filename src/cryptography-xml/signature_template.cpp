#include "deepfw/cryptography-xml/signature_template.hpp"

namespace {

struct signature_template_data
{
    deep::cryptography::xml::signed_info signed_info_;
    deepfw::core::optional<deep::cryptography::xml::key_info> key_info_;
    std::vector<deep::cryptography::xml::object> objects_;
};

}

DEEPFW_DEFINE_PIMPL(deep::cryptography::xml::signature_template, signature_template_data)

deep::cryptography::xml::signature_template::signature_template(const deep::cryptography::xml::signed_info &signed_info,
                                                                const deepfw::core::optional<deep::cryptography::xml::key_info> &key_info,
                                                                const std::vector<deep::cryptography::xml::object> &objects)
{
    deepfw::core::pimpl::construct_data(this, signed_info, key_info, objects);
}

deep::cryptography::xml::signature_template::signature_template(const signature_template &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::xml::signature_template::signature_template(signature_template &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::xml::signature_template::~signature_template()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::cryptography::xml::signature_template::set_signed_info(const deep::cryptography::xml::signed_info &signed_info)
{
    DEEPFW_D(this);
    d.signed_info_ = signed_info;
}

deep::cryptography::xml::signed_info deep::cryptography::xml::signature_template::get_signed_info() const
{
    DEEPFW_D(this);
    return d.signed_info_;
}

void deep::cryptography::xml::signature_template::set_key_info(const deepfw::core::optional<deep::cryptography::xml::key_info> &key_info)
{
    DEEPFW_D(this);
    d.key_info_ = key_info;
}

deepfw::core::optional<deep::cryptography::xml::key_info> deep::cryptography::xml::signature_template::get_key_info() const
{
    DEEPFW_D(this);
    return d.key_info_;
}

void deep::cryptography::xml::signature_template::add_object()
{
    /* ... */
}

deep::xml::element deep::cryptography::xml::signature_template::get_element_template() const
{
    DEEPFW_D(this);

    deep::xml::element signature{"Signature"};

    signature.insert_namespace(signature.end_declared_namespace(), std::string{}, "http://www.w3.org/2000/09/xmldsig#");
    signature.append_node(d.signed_info_.get_element_template());
    signature.append_node(deep::xml::element{"SignatureValue"});

    if(d.key_info_.has_value())
        signature.append_node(d.key_info_->get_element_template());

    /* append objects */

    return signature;
}

deep::cryptography::xml::signature_template& deep::cryptography::xml::signature_template::operator=(const deep::cryptography::xml::signature_template &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::cryptography::xml::signature_template& deep::cryptography::xml::signature_template::operator=(deep::cryptography::xml::signature_template &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
