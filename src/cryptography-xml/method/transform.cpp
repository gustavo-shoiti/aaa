#include "deepfw/cryptography-xml/method/transform.hpp"

#include "deepfw/core/variant.hpp"
#include "deepfw/core/binary_encoding.hpp"

#include <map>
#include <functional>
#include <algorithm>

namespace {

deepfw::core::byte_array execute_enveloped_signature(const deepfw::core::byte_array &input, deepfw::core::result_status &rs)
{
    deep::xml::document doc = deep::xml::document::load(input, rs);
    if(rs.has_failed())
        return {};

    deep::xml::element * root = doc.get_root_element();
    if(root == nullptr) {
        /* FIXME: set error */
        return {};
    }

    auto it = root->find_element("Signature");
    if(it != root->end_nodes()) {
        root->erase_node(it);
    }

    return deep::xml::element::save(*root, rs);
}

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PRIVATE transform_data
{
public:
    enum algorithm {
        base64,
        enveloped_signature,
    };

    transform_data(const deep::cryptography::xml::method::canonicalization &method) : value_{method} {}
    transform_data(algorithm method) : value_{method} {}

    std::string get_identifier() const {
        std::string identifier;
        this->value_.visit([&identifier, this](const auto &method){ identifier = this->get_identifier(method); });
        return identifier;
    }

    deepfw::core::byte_array execute(const deepfw::core::byte_array &input, deepfw::core::result_status &rs) const {
        deepfw::core::byte_array bytes;
        this->value_.visit([&input, &bytes, &rs, this](const auto &method){ bytes = this->execute(method, input, rs); });
        return bytes;
    }

    static transform_data from_identifier(const std::string &identifier, deepfw::core::result_status &rs) {

        for(const auto &it : internal_map_of_method) {
            if(it.second == identifier) {
                return transform_data{it.first};
            }
        }

        auto canonicalization = deep::cryptography::xml::method::canonicalization::from_identifier(identifier, rs);

        if(rs.has_failed())
            return {};

        return transform_data{canonicalization};
    }

private:

    transform_data() {}
    static const std::map<transform_data::algorithm, std::string> internal_map_of_method;

    deepfw::core::byte_array execute(const deep::cryptography::xml::method::canonicalization &method, const deepfw::core::byte_array &input, deepfw::core::result_status &rs) const {
        return method.execute(input, rs);
    }

    deepfw::core::byte_array execute(algorithm method, const deepfw::core::byte_array &input, deepfw::core::result_status &rs) const {

        if(method == transform_data::algorithm::base64) {
            std::string encoded = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, input);
            return deepfw::core::byte_array{encoded.begin(), encoded.end()};

        } else if(method == transform_data::algorithm::enveloped_signature) {
            return execute_enveloped_signature(input, rs);
        }

        /* FIXME: set error */
        return {};
    }

    /* usado no método público */
    std::string get_identifier(algorithm method) const
    {
        auto it = std::find_if(this->internal_map_of_method.begin(), this->internal_map_of_method.end(), [&method](const auto &value) {
            return value.first == method;
        });

        if(it != this->internal_map_of_method.end())
            return it->second;

        return {};
    }

    /* usado no método público */
    std::string get_identifier(const deep::cryptography::xml::method::canonicalization &method) const
    {
        return method.get_identifier();
    }

    deepfw::core::variant<algorithm, deep::cryptography::xml::method::canonicalization> value_;
};

const std::map<transform_data::algorithm, std::string> transform_data::internal_map_of_method =
{
    {transform_data::algorithm::base64, "http://www.w3.org/2000/09/xmldsig#base64"},
    {transform_data::algorithm::enveloped_signature, "http://www.w3.org/2000/09/xmldsig#enveloped-signature"}
};

}

DEEPFW_DEFINE_PIMPL(deep::cryptography::xml::method::transform, transform_data)

deep::cryptography::xml::method::transform::transform()
{
}

deep::cryptography::xml::method::transform::transform(const transform &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::xml::method::transform::transform(transform &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::xml::method::transform::~transform()
{
    deepfw::core::pimpl::destruct_data(this);
}

std::string deep::cryptography::xml::method::transform::get_identifier() const
{
    DEEPFW_D(this);
    return d.get_identifier();
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_identifier(const std::string &identifier, deepfw::core::result_status &rs)
{
    deep::cryptography::xml::method::transform t;

    transform_data data = transform_data::from_identifier(identifier, rs);

    if(rs.has_failed())
        return t;

    deepfw::core::pimpl::construct_data(&t, data);
    return t;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_canonicalization_method(const deep::cryptography::xml::method::canonicalization &method)
{
    deep::cryptography::xml::method::transform t;
    deepfw::core::pimpl::construct_data(&t, method);
    return t;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_base64()
{
    deep::cryptography::xml::method::transform t;
    deepfw::core::pimpl::construct_data(&t, transform_data::algorithm::base64);
    return t;
}

deep::cryptography::xml::method::transform deep::cryptography::xml::method::transform::from_enveloped_signature()
{
    deep::cryptography::xml::method::transform t;
    deepfw::core::pimpl::construct_data(&t, transform_data::algorithm::enveloped_signature);
    return t;
}

deepfw::core::byte_array deep::cryptography::xml::method::transform::execute(const deepfw::core::byte_array &input, deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);
    return d.execute(input, rs);
}

deep::cryptography::xml::method::transform& deep::cryptography::xml::method::transform::operator=(const deep::cryptography::xml::method::transform &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::cryptography::xml::method::transform& deep::cryptography::xml::method::transform::operator=(deep::cryptography::xml::method::transform &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
