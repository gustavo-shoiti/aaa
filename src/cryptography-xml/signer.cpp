#include "deepfw/cryptography-xml/signer.hpp"

#include "deepfw/xml/document.hpp"
#include "deepfw/xml/range.hpp"
#include "deepfw/xml/node_cast.hpp"

#include "deepfw/cryptography-xml/signature_template.hpp"
#include "deepfw/cryptography-xml/result_status_code/signer.hpp"

#include "deepfw/core/binary_encoding.hpp"
#include "deepfw/core/variant.hpp"

#include <iostream>
#include <sstream>

namespace {

struct DEEP_CRYPTOGRAPHY_XMLLIBRARY_PRIVATE signer_data
{
    deepfw::core::variant<
        deepfw::cryptography::pkcs12
        /* ... */
    > container_of_key_;
};

std::vector<deep::xml::element *> get_signature_templates(deep::xml::element &root)
{
    std::vector<deep::xml::element *> signature_templates;

    root.traverse_childs([&signature_templates](deep::xml::node * n) -> bool{
        if(n->get_type() != deep::xml::node_type::element)
            return false;

        deep::xml::element * e = deep::xml::node_cast<deep::xml::element *>(n);
        if(e->get_name() == "Signature") {
            signature_templates.push_back(e);
            return false;
        }

        return true;
    });

    return signature_templates;
}

deep::xml::element * get_pointer_to_signed_info(deep::xml::element &signature_template, deepfw::core::result_status &rs)
{
    auto it = signature_template.find_element("SignedInfo");
    if(it == signature_template.end_nodes()) {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("element não encontrado", "SignedInfo");
        return nullptr;
    }

    return deep::xml::node_cast<deep::xml::element *>(*it);
}

std::vector<deep::xml::element *> get_references(deep::xml::element &signature_template)
{
    std::vector<deep::xml::element *> references;

    for(auto * node : deep::xml::node_range(signature_template)) {
        if(node->get_type() != deep::xml::node_type::element)
            continue;

        deep::xml::element * reference = deep::xml::node_cast<deep::xml::element*>(node);
        if(reference->get_name() == "Reference")
            references.insert(references.end(), reference);
    }

    return references;
}

std::vector<deep::cryptography::xml::method::transform> get_transforms_in_reference(const deep::xml::element &reference, deepfw::core::result_status &rs)
{
    std::vector<deep::cryptography::xml::method::transform> transforms;
    auto transforms_iterator = reference.find_element("Transforms");
    if(transforms_iterator == reference.end_nodes()) {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("element não encontrado", "Transforms");
        return {};
    }

    for(const auto &it : deep::xml::node_range(deep::xml::node_cast<const deep::xml::element &>(**transforms_iterator))) {

        if(it->get_type() != deep::xml::node_type::element)
            continue;

        const deep::xml::element &e = deep::xml::node_cast<const deep::xml::element&>(*it);
        if(e.get_name() != "Transform") {
            rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
            rs.set_argument("element inválido dentro de Transforms", e.get_name());
            return {};
        }

        auto attribute_iterator = e.find_attribute("Algorithm");
        if(attribute_iterator == e.end_attribute()) {
            rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
            rs.set_argument("algorithm não encontrado", e.get_name());
            return {};
        }

        auto transform = deep::cryptography::xml::method::transform::from_identifier(attribute_iterator->get_value(), rs);
        if(rs.has_failed())
            return {};

        transforms.insert(transforms.end(), transform);
    }

    return transforms;
}

deep::xml::element * find_element_by_id(deep::xml::element &root, const std::string &id)
{
    for(auto &node : deep::xml::node_range(root)) {
        if(node->get_type() != deep::xml::node_type::element)
            continue;

        deep::xml::element * e = deep::xml::node_cast<deep::xml::element*>(node);

        for(auto &a : deep::xml::attr_range(*e))
            if(a.is_id() && a.get_value() == id)
                return e;

        deep::xml::element * other = find_element_by_id(*e, id);

        if(other != nullptr)
            return other;
    }

    return nullptr;
}

deep::xml::element * get_referenced_element(deep::xml::element &reference, deep::xml::element &root, deepfw::core::result_status &rs)
{
    /* TODO: pode ter URI, Type e Id */
    auto it = reference.find_attribute("URI");

    if(it == reference.end_attribute() || it->get_value().front() != '#') {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("URI não encontrada", reference.get_name());
        return nullptr;
    }

    std::string id = it->get_value();
    id.erase(id.begin());

    deep::xml::element * referenced_element =  find_element_by_id(root, id);
    if(referenced_element == nullptr) {
        rs = deep::cryptography::xml::result_status_code::signer::documento_invalido;
        rs.set_argument("element referenciado não encontrado", id);
    }

    return referenced_element;
}

void set_digest_value_in_reference(deep::xml::element &reference, const std::string &digest_value, deepfw::core::result_status &rs)
{
    auto it = reference.find_element("DigestValue");
    if(it == reference.end_nodes()) {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("element não encontrado", "DigestValue");
        return;
    }

    deep::xml::node_cast<deep::xml::element*>(*it)->append_node(deep::xml::text{digest_value});
}

std::string get_algorithm_identifier(const deep::xml::element &parent, const std::string &child_name, deepfw::core::result_status &rs)
{
    auto it = parent.find_element(child_name);
    if(it == parent.end_nodes()) {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("element não encontrado", child_name);
        return {};
    }

    deep::xml::element &canonicalization_element = deep::xml::node_cast<deep::xml::element&>(**it);

    auto attr = canonicalization_element.find_attribute("Algorithm");
    if(attr == canonicalization_element.end_attribute()) {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("algorithm não encontrado", canonicalization_element.get_name());
        return {};
    }

    return attr->get_value();
}

void set_signature_value_in_signature(deep::xml::element &signature_template, const std::string &signature_value, deepfw::core::result_status &rs)
{
    auto it = signature_template.find_element("SignatureValue");
    if(it == signature_template.end_nodes()) {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("element não encontrado", "SignatureValue");
        return;
    }

    deep::xml::node_cast<deep::xml::element*>(*it)->append_node(deep::xml::text{signature_value});
}

void set_key_info_in_signature_template(deep::xml::element &signature_template, const deepfw::cryptography::x509_certificate &certificate, deepfw::core::result_status &rs)
{
    auto key_info = signature_template.find_element("KeyInfo");
    if(key_info == signature_template.end_nodes()) {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("element não encontrado", "KeyInfo");
        return;
    }

    deep::xml::element &key_info_element = deep::xml::node_cast<deep::xml::element&>(**key_info);
    auto x509_data = key_info_element.find_element("X509Data");
    if(x509_data == key_info_element.end_nodes()) {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("element não encontrado", "X509Data");
        return;
    }

    deep::xml::element &x509_data_element = deep::xml::node_cast<deep::xml::element&>(**x509_data);
    auto x509_certificate = x509_data_element.find_element("X509Certificate");
    if(x509_certificate == x509_data_element.end_nodes()) {
        rs = deep::cryptography::xml::result_status_code::signer::template_incorreto;
        rs.set_argument("element não encontrado", "X509Certificate");
        return;
    }

    deepfw::core::byte_array der = certificate.to_byte_array(deepfw::cryptography::encoding::der, rs);
    if(rs.has_failed())
        return;

    auto pem = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, der);
    deep::xml::node_cast<deep::xml::element&>(**x509_certificate).append_node(deep::xml::text{pem});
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

    deepfw::core::byte_array digest_value = deep::xml::element::save(referenced_element, rs);
    if(rs.has_failed())
        return {};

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
                         const deepfw::cryptography::pkcs12 &pkcs12,
                         deepfw::core::result_status &rs)
{
    deepfw::core::byte_array signature_value = deep::xml::element::save(deep::xml::element{signed_info}, rs);
    if(rs.has_failed())
        return;

    std::cout << std::string{signature_value.begin(), signature_value.end()} << std::endl;
    std::cout << std::endl;

    signature_value = execute_method<deep::cryptography::xml::method::canonicalization>(signed_info, "CanonicalizationMethod", signature_value, rs);
    if(rs.has_failed())
        return;

    signature_value = execute_method<deep::cryptography::xml::method::signature>(signed_info, "SignatureMethod", pkcs12.get_evp_private_key(), signature_value, rs);
    if(rs.has_failed())
        return;

    std::string signature_value_string = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, signature_value);
    set_signature_value_in_signature(signature_template, signature_value_string, rs);
    if(rs.has_failed())
        return;

    set_key_info_in_signature_template(signature_template, pkcs12.get_certificate(), rs);
    if(rs.has_failed())
        return;
}

}

DEEPFW_DEFINE_PIMPL(deep::cryptography::xml::signer, signer_data);

deep::cryptography::xml::signer::signer(const deepfw::cryptography::pkcs12 &pkcs12)
{
    deepfw::core::pimpl::construct_data(this, pkcs12);
}

deep::cryptography::xml::signer::signer(const signer &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::xml::signer::signer(signer &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::xml::signer::~signer()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::cryptography::xml::signer::set_pkcs12(const deepfw::cryptography::pkcs12 &pkcs12)
{
    DEEPFW_D(this);
    d.container_of_key_ = pkcs12;
}

void deep::cryptography::xml::signer::execute(deep::xml::document &document,
                                              deepfw::core::result_status &rs)
{
    DEEPFW_D(this);

    deep::xml::element * root = document.get_root_element();
    if(root == nullptr) {
        rs = deep::cryptography::xml::result_status_code::signer::documento_invalido;
        rs.set_argument("root element", "nullptr");
        return;
    }

    std::vector<deep::xml::element *> signature_templates = get_signature_templates(*root);

    for(auto signature_template : signature_templates) {

        deepfw::core::byte_array bytes = deep::xml::element::save(*signature_template, rs);

        std::cout << std::string{bytes.begin(), bytes.end()} << std::endl;
        std::cout << std::endl;

        deep::xml::element * signed_info = get_pointer_to_signed_info(*signature_template, rs);
        if(rs.has_failed())
            return;

        std::vector<deep::xml::element *> references = get_references(*signed_info);
        for(auto reference : references) {
            set_digest_value(*root, *reference, rs);
            if(rs.has_failed())
                return;
        }

        d.container_of_key_.visit([&signature_template, &signed_info, &rs](const auto &keys){
            set_signature_value(*signature_template, *signed_info, keys, rs);
        });

        if(rs.has_failed())
            return;
    }
}

deep::cryptography::xml::signer& deep::cryptography::xml::signer::operator=(const deep::cryptography::xml::signer &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::cryptography::xml::signer& deep::cryptography::xml::signer::operator=(deep::cryptography::xml::signer &&other) noexcept
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}
