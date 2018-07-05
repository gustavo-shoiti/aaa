#include "deepfw/cryptography-xml/signed_info.hpp"

namespace {

struct signed_info_data
{
    deep::cryptography::xml::method::canonicalization canonicalization_;
    deep::cryptography::xml::method::signature signature_;
    std::vector<deep::cryptography::xml::reference> references_;
};

}

DEEPFW_DEFINE_PIMPL(deep::cryptography::xml::signed_info, signed_info_data)

deep::cryptography::xml::signed_info::signed_info(const deep::cryptography::xml::method::canonicalization &canonicalization_method, const deep::cryptography::xml::method::signature &signature)
{
    deepfw::core::pimpl::construct_data(this, canonicalization_method, signature, std::vector<deep::cryptography::xml::reference>{});
}

deep::cryptography::xml::signed_info::signed_info(const signed_info &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::xml::signed_info::signed_info(signed_info &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::xml::signed_info::~signed_info()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::cryptography::xml::signed_info::set_canonicalization_method(const deep::cryptography::xml::method::canonicalization &canonicalization_method)
{
    DEEPFW_D(this);
    d.canonicalization_ = canonicalization_method;
}

deep::cryptography::xml::method::canonicalization deep::cryptography::xml::signed_info::get_canonicalization_method() const
{
    DEEPFW_D(this);
    return d.canonicalization_;
}

void deep::cryptography::xml::signed_info::set_signature_method(const deep::cryptography::xml::method::signature &signature)
{
    DEEPFW_D(this);
    d.signature_ = signature;
}

deep::cryptography::xml::method::signature deep::cryptography::xml::signed_info::get_signature() const
{
    DEEPFW_D(this);
    return d.signature_;
}

void deep::cryptography::xml::signed_info::add_reference(const deep::cryptography::xml::reference &reference)
{
    DEEPFW_D(this);
    d.references_.insert(d.references_.end(), reference);
}

deep::xml::element deep::cryptography::xml::signed_info::get_element_template() const
{
    DEEPFW_D(this);

    deep::xml::element signed_info{"SignedInfo"};

    deep::xml::element &canonicalization_method = signed_info.create_element_child("CanonicalizationMethod");
    canonicalization_method.append_attribute("Algorithm", d.canonicalization_.get_identifier());

    deep::xml::element &signature_method = signed_info.create_element_child("SignatureMethod");
    signature_method.append_attribute("Algorithm", d.signature_.get_identifier());

    for(const auto &reference : d.references_)
        signed_info.append_node(reference.get_element_template());

    return signed_info;
}

deep::cryptography::xml::signed_info& deep::cryptography::xml::signed_info::operator=(const signed_info &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::cryptography::xml::signed_info& deep::cryptography::xml::signed_info::operator=(signed_info &&other) noexcept
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

