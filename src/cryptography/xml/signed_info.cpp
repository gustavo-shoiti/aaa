#include "deep/cryptography/xml/signed_info.hpp"

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::signed_info::data
{
    data(const deep::cryptography::xml::method::canonicalization &canonicalization_method, const deep::cryptography::xml::method::signature &signature)
        : canonicalization_method_(canonicalization_method),
          signature_(signature)
    {
    }

    data(const data &) = default;
    data(data &&) = default;
    ~data() = default;

    deep::cryptography::xml::method::canonicalization canonicalization_method_;
    deep::cryptography::xml::method::signature signature_;
    std::vector<deep::cryptography::xml::reference> references_;

    data& operator=(const data &) = default;
    data& operator=(data &&) = default;
};

deep::cryptography::xml::signed_info::signed_info(const deep::cryptography::xml::method::canonicalization &canonicalization_method, const deep::cryptography::xml::method::signature &signature)
    : impl_(deep::core::in_place_t(), canonicalization_method, signature)
{
}

deep::cryptography::xml::signed_info::signed_info(const signed_info &) = default;
deep::cryptography::xml::signed_info::signed_info(signed_info &&) = default;
deep::cryptography::xml::signed_info::~signed_info() = default;

void deep::cryptography::xml::signed_info::set_canonicalization_method(const deep::cryptography::xml::method::canonicalization &canonicalization_method)
{
    this->impl_->canonicalization_method_ = canonicalization_method;
}

deep::cryptography::xml::method::canonicalization deep::cryptography::xml::signed_info::get_canonicalization_method() const
{
    return this->impl_->canonicalization_method_;
}

void deep::cryptography::xml::signed_info::set_signature_method(const deep::cryptography::xml::method::signature &signature)
{
    this->impl_->signature_ = signature;
}

deep::cryptography::xml::method::signature deep::cryptography::xml::signed_info::get_signature() const
{
    return this->impl_->signature_;
}

void deep::cryptography::xml::signed_info::add_reference(const deep::cryptography::xml::reference &reference)
{
    this->impl_->references_.insert(this->impl_->references_.end(), reference);
}

deep::xml::element deep::cryptography::xml::signed_info::get_element_template(deep::core::result::status &rs) const
{
    deep::xml::element signed_info{"SignedInfo"};

    deep::xml::element canonicalization_method("CanonicalizationMethod");
    canonicalization_method.append_attribute(deep::xml::attribute("Algorithm", this->impl_->canonicalization_method_.get_identifier()), rs);
    if(rs.has_failed())
        return signed_info;

    signed_info.append_node(canonicalization_method);

    deep::xml::element signature_method("SignatureMethod");
    signature_method.append_attribute(deep::xml::attribute("Algorithm", this->impl_->signature_.get_identifier()), rs);
    if(rs.has_failed())
        return signed_info;

    signed_info.append_node(signature_method);

    for(const auto &reference : this->impl_->references_) {
        signed_info.append_node(reference.get_element_template(rs));

        if(rs.has_failed())
            return signed_info;
    }

    return signed_info;
}

deep::cryptography::xml::signed_info& deep::cryptography::xml::signed_info::operator=(const signed_info &) = default;
deep::cryptography::xml::signed_info& deep::cryptography::xml::signed_info::operator=(signed_info &&) = default;
