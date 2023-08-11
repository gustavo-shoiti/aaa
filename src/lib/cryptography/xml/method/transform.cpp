#include "deep/cryptography/xml/method/transform.hpp"
#include "deep/cryptography/xml/result_category.hpp"

#include "deep/core/variant.hpp"
#include "deep/core/binary_encoding.hpp"
#include "deep/core/text_formatter.hpp"
#include "deep/core/propagate_const.hpp"

#include "deep/xml/document.hpp"
#include "deep/xml/element.hpp"

#include <map>
#include <functional>
#include <algorithm>

namespace {

deep::core::byte_array execute_enveloped_signature(const deep::core::byte_array &input, deep::core::result::stack &rs)
{
    deep::xml::document doc = deep::xml::document::load(input, rs);
    if(rs.has_failed())
        return {};

    deep::xml::element * root = doc.get_root_element();
    if(root == nullptr) {
        rs.assign(deep::cryptography::xml::method_result_code::empty_document_t(), "enveloped-signature");
        return {};
    }

    deep::xml::mutable_node_range node_range = root->get_node_range();

    for(auto n = node_range.begin(); n != node_range.end(); n++) {

        if(n->get_type() == deep::xml::node_type::element && n->as_element()->get_name() == "Signature") {
            node_range.erase(n);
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

deep::core::byte_array execute_impl(const deep::cryptography::xml::method::canonicalization &method, const deep::core::byte_array &input, deep::core::result::stack &rs) {
    return method.execute(input, rs);
}

deep::core::byte_array execute_impl(transform_algorithm method, const deep::core::byte_array &input, deep::core::result::stack &rs) {

    if(method == transform_algorithm::base64) {
        std::string encoded = deep::core::binary_encoder::encode(deep::core::binary_encoding::base64, input);
        return deep::core::byte_array{encoded.begin(), encoded.end()};

    } else if(method == transform_algorithm::enveloped_signature) {
        return execute_enveloped_signature(input, rs);
    }

    rs.assign(deep::cryptography::xml::method_result_code::invalid_value_t(), "transform", deep::core::format("{0}", static_cast<int>(method)));
    return {};
}

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN transform_data
{
    transform_data() = default;
    transform_data(const transform_data &) = default;
    transform_data(transform_data &&) noexcept = default;
    ~transform_data() = default;
    transform_data& operator=(const transform_data &) = default;
    transform_data& operator=(transform_data &&) noexcept = default;

    deep::core::variant<transform_algorithm, deep::cryptography::xml::method::canonicalization> algorithm_;
};

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::method::transform::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<transform_data *>;

    static auto &get_storage(deep::cryptography::xml::method::transform *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::method::transform *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::method::transform::transform()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::xml::method::transform::transform(const deep::cryptography::xml::method::transform &other)
    : transform()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new transform_data(*p_other.get());
    }
}

deep::cryptography::xml::method::transform::transform(deep::cryptography::xml::method::transform &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::method::transform::~transform()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

std::string deep::cryptography::xml::method::transform::get_identifier() const
{
    std::string identifier;
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    deep::core::visit([&identifier](const auto &method) {
        identifier = get_identifier_impl(method);
    }, p->algorithm_);

    return identifier;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_identifier(const std::string &identifier, deep::core::result::stack &rs)
{
    deep::cryptography::xml::method::transform t;
    auto &tp = deep::core::pimpl::get(&t);
    if (tp == nullptr)
        tp = new transform_data;

    for(const auto &it : internal_map_of_transform_method) {
        if(it.second == identifier) {
            tp->algorithm_ = it.first;
            return t;
        }
    }

    /* Caso passe do laço anterior, significa que o algoritmo do transform é uma canonicalização */

    auto canonicalization = deep::cryptography::xml::method::canonicalization::from_identifier(identifier, rs);

    if(rs.has_failed())
        return {};

    tp->algorithm_ = canonicalization;
    return t;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_canonicalization_method(const deep::cryptography::xml::method::canonicalization &method)
{
    deep::cryptography::xml::method::transform t;
    auto &tp = deep::core::pimpl::get(&t);
    if (tp == nullptr)
        tp = new transform_data;

    tp->algorithm_ = method;
    return t;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_base64()
{
    deep::cryptography::xml::method::transform t;
    auto &tp = deep::core::pimpl::get(&t);
    if (tp == nullptr)
        tp = new transform_data;

    tp->algorithm_ = transform_algorithm::base64;
    return t;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_enveloped_signature()
{
    deep::cryptography::xml::method::transform t;
    auto &tp = deep::core::pimpl::get(&t);
    if (tp == nullptr)
        tp = new transform_data;

    tp->algorithm_ = transform_algorithm::enveloped_signature;
    return t;
}

deep::core::byte_array deep::cryptography::xml::method::transform::execute(const deep::core::byte_array &input, deep::core::result::stack &rs) const
{
    deep::core::byte_array output;
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    deep::core::visit([&output, &input, &rs](const auto &method) {
        output = execute_impl(method, input, rs);
    }, p->algorithm_);

    if(rs.has_failed())
        return {};

    return output;
}

deep::cryptography::xml::method::transform &deep::cryptography::xml::method::transform::operator=(const deep::cryptography::xml::method::transform &other)
{
    deep::cryptography::xml::method::transform(other).swap(*this);
    return *this;
}

deep::cryptography::xml::method::transform &deep::cryptography::xml::method::transform::operator=(deep::cryptography::xml::method::transform &&other) noexcept
{
    deep::cryptography::xml::method::transform(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::method::transform::swap(deep::cryptography::xml::method::transform &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
