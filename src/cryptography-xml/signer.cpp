#include "deepfw/cryptography-xml/signer.hpp"

#include "deepfw/xml/document.hpp"

#include "deepfw/cryptography-xml/signature_template.hpp"
#include "deepfw/cryptography-xml/result_status_code/signer.hpp"

#include "deepfw/core/binary_encoding.hpp"
#include "deepfw/core/variant.hpp"

#include <iostream>
#include <sstream>
#include <algorithm>

namespace {

typedef deepfw::core::variant<deepfw::cryptography::x509_certificate> type_of_certificate;
typedef deepfw::core::variant<deepfw::cryptography::evp_private_key> type_of_key;

/* Função obtida do SGDFE em xmlutilities.cpp */
deepfw::core::byte_array remove_pi_from_xml(const deepfw::core::byte_array &xml)
{
    const std::vector<deepfw::core::byte_array> pi_to_remove{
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

            return deepfw::core::byte_array(begin_it, xml.cend());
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

deep::xml::element * get_pointer_to_signed_info(deep::xml::element &signature_template, deepfw::core::result_status &rs)
{
    for(auto &n : signature_template.get_node_range()) {
        if(n.get_type() == deep::xml::node_type::element && n.as_element()->get_name() == "SignedInfo")
            return n.as_element();
    }

    rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
    rs.set_argument("element-not-found", "SignedInfo");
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

std::vector<deep::cryptography::xml::method::transform> get_transforms_in_reference(const deep::xml::element &reference, deepfw::core::result_status &rs)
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
                    rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
                    rs.set_argument("attribute-not-found", "Algorithm");
                    rs.set_argument("element-name", transform.as_element()->get_name());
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

    rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
    rs.set_argument("element-not-found", "Transforms");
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

            std::transform(name.begin(), name.end(), name.begin(), [](const int c) -> unsigned char { return deepfw::core::adjust_integral<unsigned char>(std::toupper(c)); });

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

deep::xml::element * get_referenced_element(deep::xml::element &reference, deep::xml::element &root, deepfw::core::result_status &rs)
{
    /* TODO: pode ter URI, Type e Id */

    deep::xml::mutable_attribute_range reference_attributes = reference.get_attribute_range();
    auto it = reference_attributes.find("URI", "");

    if(it == reference_attributes.end() || it->get_value().front() != '#') {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("element-not-found", reference.get_name());
        return nullptr;
    }

    std::string id = it->get_value();

    if(!id.empty() && id[0] == '#')
        id.erase(id.begin());

    deep::xml::element * referenced_element = find_element_by_id(root, id);
    if(referenced_element == nullptr) {
        rs = deep::cryptography::xml::result_status_code::signer::documento_invalido;
        rs.set_argument("referenced-element-not-found", id);
    }

    return referenced_element;
}

void set_digest_value_in_reference(deep::xml::element &reference, const std::string &digest_value, deepfw::core::result_status &rs)
{
    for(auto &node : reference.get_node_range()) {
        if(node.get_type() == deep::xml::node_type::element && node.as_element()->get_name() == "DigestValue") {
            node.as_element()->append_node(deep::xml::text(digest_value));
            return;
        }
    }

    rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
    rs.set_argument("element-not-found", "DigestValue");
}

std::string get_algorithm_identifier(const deep::xml::element &parent, const std::string &child_name, deepfw::core::result_status &rs)
{
    for(auto &node : parent.get_node_range()) {
        if(node.get_type() == deep::xml::node_type::element && node.as_element()->get_name() == child_name) {
            deep::xml::mutable_attribute_range::const_iterator it = node.as_element()->get_attribute_range().find("Algorithm", "");

            if(it == node.as_element()->get_attribute_range().end()) {
                rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
                rs.set_argument("attribute-not-found", "Algorithm");
                rs.set_argument("element", child_name);
                return {};
            }

            return it->get_value();
        }
    }

    rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
    rs.set_argument("element-not-found", child_name);
    return {};
}

void set_signature_value_in_signature(deep::xml::element &signature_template, const std::string &signature_value, deepfw::core::result_status &rs)
{
    for(auto &node : signature_template.get_node_range()) {
        if(node.get_type() == deep::xml::node_type::element && node.as_element()->get_name() == "SignatureValue") {
            node.as_element()->append_node(deep::xml::text(signature_value));
            return;
        }
    }

    rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
    rs.set_argument("element-not-found", "SignatureValue");
}

void set_key_info_in_signature_template(deep::xml::element &signature_template, const deepfw::cryptography::x509_certificate &certificate, deepfw::core::result_status &rs)
{
    for(auto &key_info_node: signature_template.get_node_range()) {
        if(key_info_node.get_type() == deep::xml::node_type::element && key_info_node.as_element()->get_name() == "KeyInfo") {

            for(auto &x509_data_node : key_info_node.as_element()->get_node_range()) {
                if(x509_data_node.get_type() == deep::xml::node_type::element && x509_data_node.as_element()->get_name() == "X509Data") {

                    for(auto &x509_certificate : x509_data_node.as_element()->get_node_range()) {
                        if(x509_certificate.get_type() == deep::xml::node_type::element && x509_certificate.as_element()->get_name() == "X509Certificate") {
                            deepfw::core::byte_array der = certificate.to_byte_array(deepfw::cryptography::encoding::der, rs);
                            if(rs.has_failed())
                                return;

                            std::string pem = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, der);
                            x509_certificate.as_element()->append_node(deep::xml::text(pem));
                            return;
                        }
                    }

                    rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
                    rs.set_argument("element-not-found", "X509Certificate");
                    return;

                }
            }

            rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
            rs.set_argument("element-not-found", "X509Data");
            return;

        }
    }

    rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
    rs.set_argument("element-not-found", "KeyInfo");
}

template <typename T, typename ...Args>
typename std::enable_if<std::is_same<
                            typename std::tuple_element<
                                sizeof... (Args) -1,
                                std::tuple<Args...>
                            >::type, deepfw::core::result_status&>::value &&
                        (std::is_same<typename std::decay<T>::type, deep::cryptography::xml::method::canonicalization>::value ||
                         std::is_same<typename std::decay<T>::type, deep::cryptography::xml::method::signature>::value ||
                         std::is_same<typename std::decay<T>::type, deep::cryptography::xml::method::digest>::value), deepfw::core::byte_array>::type
execute_method(const deep::xml::element &parent, const std::string &element_of_identifier, Args&&... a)
{
    deepfw::core::result_status &rs = std::get<sizeof... (Args)-1>(std::forward_as_tuple(std::forward<Args>(a)...));

    std::string identifier = get_algorithm_identifier(parent, element_of_identifier, rs);
    if(rs.has_failed())
        return {};

    T method = T::from_identifier(identifier, rs);
    if(rs.has_failed())
        return {};

    return method.execute(a...);
}

deepfw::core::byte_array apply_tranforms_on_referenced_element(deep::xml::element &reference, deep::xml::element &referenced_element, deepfw::core::result_status &rs)
{
    std::vector<deep::cryptography::xml::method::transform> transforms = get_transforms_in_reference(reference, rs);
    if(rs.has_failed())
        return {};

    deep::xml::document document_referenced_element;
    document_referenced_element.append_node(referenced_element, rs);

    if(rs.has_failed())
        return {};

    deepfw::core::byte_array digest_value = deep::xml::document::save(document_referenced_element, rs);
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

void set_digest_value(deep::xml::element &root, deep::xml::element &reference, deepfw::core::result_status &rs)
{
    deep::xml::element * referenced_element = get_referenced_element(reference, root, rs);
    if(rs.has_failed())
        return;

    deepfw::core::byte_array digest_value = apply_tranforms_on_referenced_element(reference, *referenced_element, rs);
    if(rs.has_failed())
        return;

    digest_value = execute_method<deep::cryptography::xml::method::digest>(reference, "DigestMethod", digest_value, rs);
    if(rs.has_failed())
        return;

    std::string digest_value_string = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, digest_value);
    set_digest_value_in_reference(reference, digest_value_string, rs);
    if(rs.has_failed())
        return;
}

void set_signature_value(deep::xml::element &signature_template,
                         const deep::xml::element &signed_info,
                         const type_of_certificate &certificate,
                         const type_of_key &key,
                         deepfw::core::result_status &rs)
{
    deep::xml::document document_signed_info;
    document_signed_info.append_node(signed_info, rs);

    if(rs.has_failed())
        return;

    deepfw::core::byte_array signature_value = deep::xml::document::save(document_signed_info, rs);
    if(rs.has_failed())
        return;

    signature_value = remove_pi_from_xml(signature_value);

    signature_value = execute_method<deep::cryptography::xml::method::canonicalization>(signed_info, "CanonicalizationMethod", signature_value, rs);
    if(rs.has_failed())
        return;

    key.visit([&signature_value, &signed_info, &rs](const auto &key) {
        signature_value = execute_method<deep::cryptography::xml::method::signature>(signed_info, "SignatureMethod", key, signature_value, rs);
    });

    if(rs.has_failed())
        return;

    std::string signature_value_string = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, signature_value);
    set_signature_value_in_signature(signature_template, signature_value_string, rs);
    if(rs.has_failed())
        return;

    certificate.visit([&signature_template, &rs](const auto &certificate) {
        set_key_info_in_signature_template(signature_template, certificate, rs);
    });

    if(rs.has_failed())
        return;
}

}

struct DEEP_CRYPTOGRAPHY_XMLLIBRARY_PRIVATE deep::cryptography::xml::signer::data
{
    data(const deepfw::cryptography::x509_certificate &certificate, const deepfw::cryptography::evp_private_key &key)
        : certificate_(certificate),
          key_(key)
    {
    }

    data(const data &) = default;
    data(data &&) = default;

    deepfw::core::variant<
        deepfw::cryptography::x509_certificate
        /* ... */
    > certificate_;

    deepfw::core::variant<
        deepfw::cryptography::evp_private_key
        /* ... */
    > key_;

    data& operator=(const data &) = default;
    data& operator=(data &&) = default;
};

deep::cryptography::xml::signer::signer(const deepfw::cryptography::x509_certificate &certificate, const deepfw::cryptography::evp_private_key &key)
    : impl_(deepfw::core::in_place, certificate, key)
{
}

deep::cryptography::xml::signer::signer(const signer &) = default;
deep::cryptography::xml::signer::signer(signer &&) = default;
deep::cryptography::xml::signer::~signer() = default;

void deep::cryptography::xml::signer::set_certificate(const deepfw::cryptography::x509_certificate &certificate)
{
    this->impl_->certificate_ = certificate;
}

void deep::cryptography::xml::signer::set_key(const deepfw::cryptography::evp_private_key &key)
{
    this->impl_->key_ = key;
}

void deep::cryptography::xml::signer::execute(deep::xml::document &document,
                                              deepfw::core::result_status &rs)
{
    deep::xml::element * root = document.get_root_element();
    if(root == nullptr) {
        rs = deep::cryptography::xml::result_status_code::signer::documento_invalido;
        rs.set_argument("root-element", "nullptr");
        return;
    }

    this->execute(*root, rs);
}

void deep::cryptography::xml::signer::execute(deep::xml::element &root,
                                              deepfw::core::result_status &rs)
{
    std::vector<deep::xml::element *> signature_templates = get_signature_templates(root);

    for(auto signature_template : signature_templates) {

        deep::xml::document document_signature_element;

        /* É feito a cópia do elemento, pois é necessário posteriormente alterar o template */
        /* inserindo o valor da assinatura no documento recebido como argumento */
        document_signature_element.append_node(*signature_template, rs);
        if(rs.has_failed())
            return;

        deepfw::core::byte_array bytes = deep::xml::document::save(document_signature_element, rs);
        if(rs.has_failed())
            return;

        bytes = remove_pi_from_xml(bytes);

        deep::xml::element * signed_info = get_pointer_to_signed_info(*signature_template, rs);
        if(rs.has_failed())
            return;

        std::vector<deep::xml::element *> references = get_references(*signed_info);

        if(references.empty()) {
            rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
            rs.set_argument("number-of-references", "0");
            return;
        }

        for(auto reference : references) {
            set_digest_value(root, *reference, rs);
            if(rs.has_failed())
                return;
        }

        set_signature_value(*signature_template, *signed_info, this->impl_->certificate_, this->impl_->key_, rs);

        if(rs.has_failed())
            return;
    }
}



deep::cryptography::xml::signer& deep::cryptography::xml::signer::operator=(const deep::cryptography::xml::signer &) = default;
deep::cryptography::xml::signer& deep::cryptography::xml::signer::operator=(deep::cryptography::xml::signer &&) = default;
