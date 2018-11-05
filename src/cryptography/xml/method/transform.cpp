#include "deep/cryptography/xml/method/transform.hpp"
#include "deep/cryptography/xml/result_status_code/signer.hpp"
#include "deep/cryptography/xml/result_status_code/method.hpp"

#include "deep/core/variant.hpp"
#include "deep/core/binary_encoding.hpp"
#include "deep/core/integral.hpp"

#include "deep/xml/document.hpp"
#include "deep/xml/element.hpp"

#include <map>
#include <functional>
#include <algorithm>

namespace {

deep::core::byte_array execute_enveloped_signature(const deep::core::byte_array &input, deep::core::result_status &rs)
{
    deep::xml::document doc = deep::xml::document::load(input, rs);
    if(rs.has_failed())
        return {};

    deep::xml::element * root = doc.get_root_element();
    if(root == nullptr) {
        rs = deep::cryptography::xml::result_status_code::signer::documento_invalido;
        rs.set_argument("document", "nullptr");
        rs.set_argument("transform-method", "enveloped_signature");
        return {};
    }

    deep::xml::mutable_node_range node_range = root->get_node_range();
    for(auto n = node_range.begin(); n != node_range.end(); n++) {

        if(n->get_type() == deep::xml::node_type::element && n->as_element()->get_name() == "Signature") {
            root->get_node_range().erase(n);
            break;
        }
    }

    return deep::xml::document::save(doc, rs);
}

enum class transform_algorithm : int {
    base64,
    enveloped_signature
};

const std::map<transform_algorithm, std::string> internal_map_of_transform_method =
{
    {transform_algorithm::base64, "http://www.w3.org/2000/09/xmldsig#base64"},
    {transform_algorithm::enveloped_signature, "http://www.w3.org/2000/09/xmldsig#enveloped-signature"}
};

std::string get_identifier_impl(transform_algorithm method)
{
    auto it = std::find_if(internal_map_of_transform_method.begin(), internal_map_of_transform_method.end(), [&method](const auto &value) {
        return value.first == method;
    });

    if(it != internal_map_of_transform_method.end())
        return it->second;

    return {};
}

std::string get_identifier_impl(const deep::cryptography::xml::method::canonicalization &method)
{
    return method.get_identifier();
}

deep::core::byte_array execute_impl(const deep::cryptography::xml::method::canonicalization &method, const deep::core::byte_array &input, deep::core::result_status &rs) {
    return method.execute(input, rs);
}

deep::core::byte_array execute_impl(transform_algorithm method, const deep::core::byte_array &input, deep::core::result_status &rs) {

    if(method == transform_algorithm::base64) {
        std::string encoded = deep::core::binary_encoder::encode(deep::core::binary_encoding::base64, input);
        return deep::core::byte_array{encoded.begin(), encoded.end()};

    } else if(method == transform_algorithm::enveloped_signature) {
        return execute_enveloped_signature(input, rs);
    }

    rs = deep::cryptography::xml::result_status_code::method::valor_invalido;
    rs.set_argument("method-name", "transform");
    rs.set_argument("value", deep::core::integral_to_string(deep::core::adjust_integral<unsigned int>(static_cast<int>(method))));
    return {};
}

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::method::transform::data
{
    data() = default;
    data(const data &) = default;
    data(data &&) = default;
    ~data() = default;

    deep::core::variant<transform_algorithm, deep::cryptography::xml::method::canonicalization> algorithm_;

    data& operator=(const data &) = default;
    data& operator=(data &&) = default;
};

deep::cryptography::xml::method::transform::transform() = default;
deep::cryptography::xml::method::transform::transform(const transform &) = default;
deep::cryptography::xml::method::transform::transform(transform &&) = default;
deep::cryptography::xml::method::transform::~transform() = default;

std::string deep::cryptography::xml::method::transform::get_identifier() const
{
    std::string identifier;
    deep::core::visit([&identifier](const auto &method) {
        identifier = get_identifier_impl(method);
    }, this->impl_->algorithm_);

    return identifier;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_identifier(const std::string &identifier, deep::core::result_status &rs)
{
    deep::cryptography::xml::method::transform t;

    for(const auto &it : internal_map_of_transform_method) {
        if(it.second == identifier) {
            t.impl_->algorithm_ = it.first;
            return t;
        }
    }

    /* Caso passe do laço anterior, significa que o algoritmo do transform é uma canonicalização */

    auto canonicalization = deep::cryptography::xml::method::canonicalization::from_identifier(identifier, rs);

    if(rs.has_failed())
        return {};

    t.impl_->algorithm_ = canonicalization;
    return t;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_canonicalization_method(const deep::cryptography::xml::method::canonicalization &method)
{
    deep::cryptography::xml::method::transform t;
    t.impl_->algorithm_ = method;
    return t;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_base64()
{
    deep::cryptography::xml::method::transform t;
    t.impl_->algorithm_ = transform_algorithm::base64;
    return t;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_enveloped_signature()
{
    deep::cryptography::xml::method::transform t;
    t.impl_->algorithm_ = transform_algorithm::enveloped_signature;
    return t;
}

deep::core::byte_array deep::cryptography::xml::method::transform::execute(const deep::core::byte_array &input, deep::core::result_status &rs) const
{
    deep::core::byte_array output;
    deep::core::visit([&output, &input, &rs](const auto &method) {
        output = execute_impl(method, input, rs);
    }, this->impl_->algorithm_);

    if(rs.has_failed())
        return {};

    return output;
}

deep::cryptography::xml::method::transform& deep::cryptography::xml::method::transform::operator=(const deep::cryptography::xml::method::transform &other) = default;
deep::cryptography::xml::method::transform& deep::cryptography::xml::method::transform::operator=(deep::cryptography::xml::method::transform &&other) = default;
