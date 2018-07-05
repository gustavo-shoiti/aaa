#include "deepfw/cryptography-xml/signature_template.hpp"

struct DEEP_CRYPTOGRAPHY_XMLLIBRARY_PRIVATE deep::cryptography::xml::signature_template::data
{
    data(const deep::cryptography::xml::signed_info &signed_info,
         const deepfw::core::optional<deep::cryptography::xml::key_info> &key_info,
         const std::vector<deep::cryptography::xml::object> &objects)
        : signed_info_(signed_info),
          key_info_(key_info),
          objects_(objects)
    {
    }

    deep::cryptography::xml::signed_info signed_info_;
    deepfw::core::optional<deep::cryptography::xml::key_info> key_info_;
    std::vector<deep::cryptography::xml::object> objects_;
};

deep::cryptography::xml::signature_template::signature_template(const deep::cryptography::xml::signed_info &signed_info,
                                                                const deepfw::core::optional<deep::cryptography::xml::key_info> &key_info,
                                                                const std::vector<deep::cryptography::xml::object> &objects)
    : impl_(deepfw::core::in_place, signed_info, key_info, objects)
{
}

deep::cryptography::xml::signature_template::signature_template(const signature_template &) = default;
deep::cryptography::xml::signature_template::signature_template(signature_template &&) = default;
deep::cryptography::xml::signature_template::~signature_template() = default;

void deep::cryptography::xml::signature_template::set_signed_info(const deep::cryptography::xml::signed_info &signed_info)
{
    this->impl_->signed_info_ = signed_info;
}

deep::cryptography::xml::signed_info deep::cryptography::xml::signature_template::get_signed_info() const
{
    return this->impl_->signed_info_;
}

void deep::cryptography::xml::signature_template::set_key_info(const deepfw::core::optional<deep::cryptography::xml::key_info> &key_info)
{
    this->impl_->key_info_ = key_info;
}

deepfw::core::optional<deep::cryptography::xml::key_info> deep::cryptography::xml::signature_template::get_key_info() const
{
    return this->impl_->key_info_;
}

//void deep::cryptography::xml::signature_template::append_object()
//{
//    /* TODO */
//}

deep::xml::element deep::cryptography::xml::signature_template::get_element_template(deepfw::core::result_status &rs) const
{
    deep::xml::element signature{"Signature"};
    signature.append_namespace(deep::xml::namespace_id(std::string(), "http://www.w3.org/2000/09/xmldsig#"), rs);
    if(rs.has_failed())
        return signature;

    signature.append_node(this->impl_->signed_info_.get_element_template(rs));
    if(rs.has_failed())
        return signature;

    signature.append_node(deep::xml::element{"SignatureValue"});

    if(this->impl_->key_info_.has_value()) {
        signature.append_node(this->impl_->key_info_->get_element_template(rs));
        if(rs.has_failed())
            return signature;
    }

    /* TODO: append objects */

    return signature;
}

deep::cryptography::xml::signature_template& deep::cryptography::xml::signature_template::operator=(const deep::cryptography::xml::signature_template &) = default;
deep::cryptography::xml::signature_template& deep::cryptography::xml::signature_template::operator=(deep::cryptography::xml::signature_template &&) = default;
