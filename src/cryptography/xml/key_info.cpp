#include "deep/cryptography/xml/key_info.hpp"

#include <vector>

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::key_info::data
{
    std::vector<deep::xml::element> elements_;
};

deep::cryptography::xml::key_info::key_info() = default;
deep::cryptography::xml::key_info::key_info(const key_info &) = default;
deep::cryptography::xml::key_info::key_info(key_info &&) = default;
deep::cryptography::xml::key_info::~key_info() = default;

void deep::cryptography::xml::key_info::add_X509()
{
    deep::xml::element x509_data{"X509Data"};
    x509_data.append_node(deep::xml::element{"X509Certificate"});

    this->impl_->elements_.insert(this->impl_->elements_.end(), x509_data);
}

deep::xml::element deep::cryptography::xml::key_info::get_element_template(deep::core::result::status &) const
{
    deep::xml::element key_info{"KeyInfo"};
    for(const auto &e : this->impl_->elements_)
        key_info.append_node(e);

    return key_info;
}

deep::cryptography::xml::key_info& deep::cryptography::xml::key_info::operator=(const deep::cryptography::xml::key_info &) = default;
deep::cryptography::xml::key_info& deep::cryptography::xml::key_info::operator=(deep::cryptography::xml::key_info &&) = default;
