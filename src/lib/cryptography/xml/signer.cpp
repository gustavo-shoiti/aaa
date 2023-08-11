#include "deep/cryptography/xml/signer.hpp"

#include "deep/xml/document.hpp"

#include "deep/cryptography/xml/signature_template.hpp"
#include "deep/cryptography/xml/result_category.hpp"

#include "deep/core/binary_encoding.hpp"
#include "deep/core/variant.hpp"
#include "deep/core/propagate_const.hpp"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <cstring>

namespace {

typedef deep::core::variant<deep::cryptography::x509_certificate> type_of_certificate;
typedef deep::core::variant<deep::cryptography::evp_private_key> type_of_key;

/* Função obtida do SGDFE em xmlutilities.cpp */
deep::core::byte_array remove_pi_from_xml(const deep::core::byte_array &xml)
{
    const std::vector<deep::core::byte_array> pi_to_remove{
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>",
        "<?xml version=\"1.0\"?>"
    };

    for(const auto &pi : pi_to_remove) {
        /* Seria muito bom se tivesse um "starts_with()" no byte_array né... (https://wg21.link/p0457) */
        if(xml.size() >= pi.size() && std::memcmp(xml.data(), pi.data(), pi.size()) == 0) {
            std::size_t size_to_remove = pi.size();

            while(size_to_remove < xml.size() && (xml[size_to_remove] == '\r' ||
                                                  xml[size_to_remove] == '\n' ||
                                                  xml[size_to_remove] == '\t' ||
                                                  xml[size_to_remove] == ' '))
            {
                size_to_remove++;
            }

            if(size_to_remove >= xml.size())
                return {};

            /*
            * Estou utilizando o std::advance porque se passar xml.cbegin() + size_to_remove para
            * construir o byte_array o compilador escolhe outro construtor.
            */
            auto begin_it = xml.cbegin();

            std::advance(begin_it, size_to_remove);

            return deep::core::byte_array(begin_it, xml.cend());
        }
    }

    return xml;
}

std::vector<deep::xml::element *> get_signature_templates(deep::xml::element &root)
{
    std::vector<deep::xml::element *> signature_templates;

    for(auto &n : root.get_node_range()) {
        if(n.get_type() == deep::xml::node_type::element) {
            deep::xml::element * e = n.as_element();

            if(e->get_name() == "Signature") {
                signature_templates.insert(signature_templates.end(), e);
                continue;
            }

            std::vector<deep::xml::element *> signature_childs = get_signature_templates(*e);
            signature_templates.insert(signature_templates.end(), signature_childs.begin(), signature_childs.end());
        }
    }

    return signature_templates;
}

deep::xml::element * get_pointer_to_signed_info(deep::xml::element &signature_template, deep::core::result::stack &rs)
{
    for(auto &n : signature_template.get_node_range()) {
        if(n.get_type() == deep::xml::node_type::element && n.as_element()->get_name() == "SignedInfo")
            return n.as_element();
    }

    rs.assign(deep::cryptography::xml::signer_result_code::element_not_found_t(), "SignedInfo");
    return nullptr;
}

std::vector<deep::xml::element *> get_references(deep::xml::element &signed_info)
{
    std::vector<deep::xml::element *> references;

    for(auto &node : signed_info.get_node_range()) {
        if(node.get_type() != deep::xml::node_type::element)
            continue;

        if(node.as_element()->get_name() == "Reference")
            references.insert(references.end(), node.as_element());
    }

    return references;
}

std::vector<deep::cryptography::xml::method::transform> get_transforms_in_reference(const deep::xml::element &reference, deep::core::result::stack &rs)
{
    for(const auto &node : reference.get_node_range()) {
        if(node.get_type() == deep::xml::node_type::element && node.as_element()->get_name() == "Transforms") {
            std::vector<deep::cryptography::xml::method::transform> transforms;

            for(const auto &transform : node.as_element()->get_node_range()) {
                if(transform.get_type() != deep::xml::node_type::element)
                    continue;

                deep::xml::const_attribute_range attribute_range = transform.as_element()->get_attribute_range();

                auto attribute_iterator = transform.as_element()->get_attribute_range().find("Algorithm", "");
                if(attribute_iterator == attribute_range.end()) {
                    rs.assign(deep::cryptography::xml::signer_result_code::attribute_not_found_t(), "Algorithm", *transform.as_element());
                    return {};
                }

                auto transform_method = deep::cryptography::xml::method::transform::from_identifier(attribute_iterator->get_value(), rs);
                if(rs.has_failed())
                    return {};

                transforms.insert(transforms.end(), transform_method);
            }

            return transforms;
        }
    }

    rs.assign(deep::cryptography::xml::signer_result_code::element_not_found_t(), "Transforms");
    return {};
}

deep::xml::element * find_element_by_id(deep::xml::element &root, const std::string &id)
{
    for(auto &node : root.get_node_range()) {
        if(node.get_type() != deep::xml::node_type::element)
            continue;

        deep::xml::element * current_element = node.as_element();

        for(auto &attr : current_element->get_attribute_range()) {
            std::string name = attr.get_name();

            std::transform(name.begin(), name.end(), name.begin(), [](const int c) -> unsigned char { return deep::core::adjust_integral<unsigned char>(std::toupper(c)); });

            if(name == "ID" && attr.get_value() == id) {
                return node.as_element();
            }
        }

        deep::xml::element * target_element = find_element_by_id(*current_element, id);
        if(target_element != nullptr)
            return target_element;
    }

    return nullptr;
}

deep::xml::element * get_referenced_element(deep::xml::element &reference, deep::xml::element &root, deep::core::result::stack &rs)
{
    /* TODO: pode ter URI, Type e Id */

    deep::xml::mutable_attribute_range reference_attributes = reference.get_attribute_range();
    auto it = reference_attributes.find("URI", "");

    if(it == reference_attributes.end()) {
        rs.assign(deep::cryptography::xml::signer_result_code::attribute_not_found_t(), "URI", reference);
        return nullptr;
    }

    if(it->get_value().front() != '#') {
        rs.assign(deep::cryptography::xml::signer_result_code::invalid_attribute_t(), *it);
        return nullptr;
    }

    std::string id = it->get_value();
    id.erase(id.begin());

    deep::xml::element * referenced_element = find_element_by_id(root, id);
    if(referenced_element == nullptr) {
        rs.assign(deep::cryptography::xml::signer_result_code::referenced_element_not_found_t(), id);
        return nullptr;
    }

    return referenced_element;
}

void set_digest_value_in_reference(deep::xml::element &reference, const std::string &digest_value, deep::core::result::stack &rs)
{
    for(auto &node : reference.get_node_range()) {
        if(node.get_type() == deep::xml::node_type::element && node.as_element()->get_name() == "DigestValue") {
            node.as_element()->append_node(deep::xml::text(digest_value));
            return;
        }
    }

    rs.assign(deep::cryptography::xml::signer_result_code::element_not_found_t(), "DigestValue");
}

std::string get_algorithm_identifier(const deep::xml::element &parent, const std::string &child_name, deep::core::result::stack &rs)
{
    for(auto &node : parent.get_node_range()) {
        if(node.get_type() == deep::xml::node_type::element && node.as_element()->get_name() == child_name) {
            deep::xml::mutable_attribute_range::const_iterator it = node.as_element()->get_attribute_range().find("Algorithm", "");

            if(it == node.as_element()->get_attribute_range().end()) {
                rs.assign(deep::cryptography::xml::signer_result_code::attribute_not_found_t(), "Algorithm", *node.as_element());
                return {};
            }

            return it->get_value();
        }
    }

    rs.assign(deep::cryptography::xml::signer_result_code::element_not_found_t(), child_name);
    return {};
}

void set_signature_value_in_signature(deep::xml::element &signature_template, const std::string &signature_value, deep::core::result::stack &rs)
{
    for(auto &node : signature_template.get_node_range()) {
        if(node.get_type() == deep::xml::node_type::element && node.as_element()->get_name() == "SignatureValue") {
            node.as_element()->append_node(deep::xml::text(signature_value));
            return;
        }
    }

    rs.assign(deep::cryptography::xml::signer_result_code::element_not_found_t(), "SignatureValue");
}

void set_key_info_in_signature_template(deep::xml::element &signature_template, const deep::cryptography::x509_certificate &certificate, deep::core::result::stack &rs)
{
    for(auto &key_info_node: signature_template.get_node_range()) {
        if(key_info_node.get_type() == deep::xml::node_type::element && key_info_node.as_element()->get_name() == "KeyInfo") {

            for(auto &x509_data_node : key_info_node.as_element()->get_node_range()) {
                if(x509_data_node.get_type() == deep::xml::node_type::element && x509_data_node.as_element()->get_name() == "X509Data") {

                    for(auto &x509_certificate : x509_data_node.as_element()->get_node_range()) {
                        if(x509_certificate.get_type() == deep::xml::node_type::element && x509_certificate.as_element()->get_name() == "X509Certificate") {
                            deep::core::byte_array der = certificate.to_byte_array(deep::cryptography::encoding::der, rs);
                            if(rs.has_failed())
                                return;

                            std::string pem = deep::core::binary_encoder::encode(deep::core::binary_encoding::base64, der);
                            x509_certificate.as_element()->append_node(deep::xml::text(pem));
                            return;
                        }
                    }

                    rs.assign(deep::cryptography::xml::signer_result_code::element_not_found_t(), "X509Certificate");
                    return;
                }
            }

            rs.assign(deep::cryptography::xml::signer_result_code::element_not_found_t(), "X509Data");
            return;

        }
    }

    rs.assign(deep::cryptography::xml::signer_result_code::element_not_found_t(), "KeyInfo");
}

template <typename T, typename ...Args>
typename std::enable_if<std::is_same<
                            typename std::tuple_element<
                                sizeof... (Args) -1,
                                std::tuple<Args...>
                            >::type, deep::core::result::stack &>::value &&
                        (std::is_same<typename std::decay<T>::type, deep::cryptography::xml::method::canonicalization>::value ||
                         std::is_same<typename std::decay<T>::type, deep::cryptography::xml::method::signature>::value ||
                         std::is_same<typename std::decay<T>::type, deep::cryptography::xml::method::digest>::value), deep::core::byte_array>::type
execute_method(const deep::xml::element &parent, const std::string &element_of_identifier, Args&&... a)
{
    deep::core::result::stack &rs = std::get<sizeof... (Args)-1>(std::forward_as_tuple(std::forward<Args>(a)...));

    std::string identifier = get_algorithm_identifier(parent, element_of_identifier, rs);
    if(rs.has_failed())
        return {};

    T method = T::from_identifier(identifier, rs);
    if(rs.has_failed())
        return {};

    return method.execute(a...);
}

deep::core::byte_array apply_tranforms_on_referenced_element(deep::xml::element &reference, deep::xml::element &referenced_element, deep::core::result::stack &rs)
{
    std::vector<deep::cryptography::xml::method::transform> transforms = get_transforms_in_reference(reference, rs);
    if(rs.has_failed())
        return {};

    deep::xml::document document_referenced_element;
    document_referenced_element.append_node(referenced_element, rs);

    if(rs.has_failed())
        return {};

    deep::core::byte_array digest_value = deep::xml::document::save(document_referenced_element, rs);
    if(rs.has_failed())
        return {};

    digest_value = remove_pi_from_xml(digest_value);

    for(const auto &transform : transforms) {
        digest_value = transform.execute(digest_value, rs);
        if(rs.has_failed())
            return {};
    }

    return digest_value;
}

void set_digest_value(deep::xml::element &root, deep::xml::element &reference, deep::core::result::stack &rs)
{
    deep::xml::element * referenced_element = get_referenced_element(reference, root, rs);
    if(rs.has_failed())
        return;

    deep::core::byte_array digest_value = apply_tranforms_on_referenced_element(reference, *referenced_element, rs);
    if(rs.has_failed())
        return;

    digest_value = execute_method<deep::cryptography::xml::method::digest>(reference, "DigestMethod", digest_value, rs);
    if(rs.has_failed())
        return;

    std::string digest_value_string = deep::core::binary_encoder::encode(deep::core::binary_encoding::base64, digest_value);
    set_digest_value_in_reference(reference, digest_value_string, rs);
    if(rs.has_failed())
        return;
}

void set_signature_value(deep::xml::element &signature_template,
                         const deep::xml::element &signed_info,
                         const type_of_certificate &certificate,
                         const type_of_key &key,
                         deep::core::result::stack &rs)
{
    deep::xml::document document_signed_info;
    document_signed_info.append_node(signed_info, rs);

    if(rs.has_failed())
        return;

    deep::core::byte_array signature_value = deep::xml::document::save(document_signed_info, rs);
    if(rs.has_failed())
        return;

    signature_value = remove_pi_from_xml(signature_value);

    signature_value = execute_method<deep::cryptography::xml::method::canonicalization>(signed_info, "CanonicalizationMethod", signature_value, rs);
    if(rs.has_failed())
        return;

    deep::core::visit([&signature_value, &signed_info, &rs](const auto &key) {
        signature_value = execute_method<deep::cryptography::xml::method::signature>(signed_info, "SignatureMethod", key, signature_value, rs);
    }, key);

    if(rs.has_failed())
        return;

    std::string signature_value_string = deep::core::binary_encoder::encode(deep::core::binary_encoding::base64, signature_value);
    set_signature_value_in_signature(signature_template, signature_value_string, rs);
    if(rs.has_failed())
        return;

    deep::core::visit([&signature_template, &rs](const auto &certificate) {
        set_key_info_in_signature_template(signature_template, certificate, rs);
    }, certificate);

    if(rs.has_failed())
        return;
}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN signer_data
{
    signer_data(const deep::cryptography::x509_certificate &certificate, const deep::cryptography::evp_private_key &key)
        : certificate_(certificate),
          key_(key)
    {
    }

    signer_data(const signer_data &other) = default;
    signer_data(signer_data &&other) noexcept = default;

    deep::core::variant<
        deep::cryptography::x509_certificate
        /* ... */
    > certificate_;

    deep::core::variant<
        deep::cryptography::evp_private_key
        /* ... */
    > key_;

    signer_data& operator=(const signer_data &other) = default;
    signer_data& operator=(signer_data &&other) noexcept = default;
};

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::signer::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<signer_data *>;

    static auto &get_storage(deep::cryptography::xml::signer *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::signer *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::signer::signer(const deep::cryptography::x509_certificate &certificate, const deep::cryptography::evp_private_key &key)
{
    deep::core::pimpl::construct_on(this, nullptr);
    auto &p = deep::core::pimpl::get(this);
    p = new signer_data(certificate, key);
}

deep::cryptography::xml::signer::signer(const signer &other)
{
    deep::core::pimpl::construct_on(this, nullptr);
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new signer_data(*p_other.get());
    }
}

deep::cryptography::xml::signer::signer(signer &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::signer::~signer()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::cryptography::xml::signer::set_certificate(const deep::cryptography::x509_certificate &certificate)
{
    auto &p = deep::core::pimpl::get(this);
    p->certificate_ = certificate;
}

void deep::cryptography::xml::signer::set_key(const deep::cryptography::evp_private_key &key)
{
    auto &p = deep::core::pimpl::get(this);
    p->key_ = key;
}

void deep::cryptography::xml::signer::execute(deep::xml::document &document, deep::core::result::stack &rs)
{
    deep::xml::element * root = document.get_root_element();
    if(root == nullptr) {
        rs.assign(deep::cryptography::xml::signer_result_code::empty_document_t());
        return;
    }

    this->execute(*root, rs);
}

void deep::cryptography::xml::signer::execute(deep::xml::element &root, deep::core::result::stack &rs)
{
    std::vector<deep::xml::element *> signature_templates = get_signature_templates(root);

    for(auto signature_template : signature_templates) {

        deep::xml::document document_signature_element;

        /* É feito a cópia do elemento, pois é necessário posteriormente alterar o template */
        /* inserindo o valor da assinatura no documento recebido como argumento */
        document_signature_element.append_node(*signature_template, rs);
        if(rs.has_failed())
            return;

        deep::core::byte_array bytes = deep::xml::document::save(document_signature_element, rs);
        if(rs.has_failed())
            return;

        bytes = remove_pi_from_xml(bytes);

        deep::xml::element * signed_info = get_pointer_to_signed_info(*signature_template, rs);
        if(rs.has_failed())
            return;

        std::vector<deep::xml::element *> references = get_references(*signed_info);

        if(references.empty()) {
            rs.assign(deep::cryptography::xml::signer_result_code::no_reference_found_t());
            return;
        }

        for(auto reference : references) {
            set_digest_value(root, *reference, rs);
            if(rs.has_failed())
                return;
        }

        auto &p = deep::core::pimpl::get(this);
        set_signature_value(*signature_template, *signed_info, p->certificate_, p->key_, rs);

        if(rs.has_failed())
            return;
    }
}

deep::cryptography::xml::signer& deep::cryptography::xml::signer::operator=(const signer &other)
{
    deep::cryptography::xml::signer(other).swap(*this);
    return *this;
}

deep::cryptography::xml::signer& deep::cryptography::xml::signer::operator=(signer &&other) noexcept
{
    deep::cryptography::xml::signer(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::signer::swap(deep::cryptography::xml::signer &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
