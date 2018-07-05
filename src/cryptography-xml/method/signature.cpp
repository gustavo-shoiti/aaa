#include "deepfw/cryptography-xml/method/signature.hpp"
#include "deepfw/cryptography-xml/result_status_code/method.hpp"

#include "deepfw/cryptography/cryptographic_system.hpp"

#include <unordered_map>
#include <algorithm>

namespace {

enum class encryption : int {
    rsa,
    dsa,
    ecdsa
};

}

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PRIVATE signature_id
{
public:
    /* constroi com o padrão para a assinatura, RSA-SHA1 */
    signature_id()
        : encryption_{encryption::rsa},
          hash_algorithm_{deep::cryptography::cryptographic_hash::algorithm::sha1}
    {}

    signature_id(encryption e, deep::cryptography::cryptographic_hash::algorithm h)
        : encryption_{e},
          hash_algorithm_{h}
    {}

    unsigned int generate_hash_key() const {
        unsigned int encryption_integer = 0;
        unsigned int hash_function_integer = 0;

        switch(this->encryption_) {
        case encryption::rsa: encryption_integer = 1; break;
        case encryption::dsa: encryption_integer = 2; break;
        case encryption::ecdsa: encryption_integer = 3; break;
        }

        switch(this->hash_algorithm_) {
        case deep::cryptography::cryptographic_hash::algorithm::sha1: hash_function_integer = 1; break;
        case deep::cryptography::cryptographic_hash::algorithm::sha256: hash_function_integer = 2; break;
        case deep::cryptography::cryptographic_hash::algorithm::sha224: hash_function_integer = 3; break;
        case deep::cryptography::cryptographic_hash::algorithm::sha384: hash_function_integer = 4; break;
        case deep::cryptography::cryptographic_hash::algorithm::sha512: hash_function_integer = 5; break;
        }

        return (encryption_integer * 10) + hash_function_integer;
    }

    bool operator==(const signature_id &other) const {
        return this->encryption_ == other.encryption_ && this->hash_algorithm_ == other.hash_algorithm_;
    }

    encryption encryption_;
    deep::cryptography::cryptographic_hash::algorithm hash_algorithm_;
};

namespace std {

template <> struct hash<signature_id>
{
    typedef signature_id argument_type;
    typedef unsigned int result_type;
    result_type operator()(argument_type const& s) const
    {
        return s.generate_hash_key();
    }
};

} /* std */

struct DEEP_CRYPTOGRAPHY_XMLLIBRARY_PRIVATE deep::cryptography::xml::method::signature::data
{
    data() = default;
    data(const data &) = default;
    data(data &&) = default;
    ~data() = default;

    signature_id signature_id_;

    data& operator=(const data &) = default;
    data& operator=(data &&) = default;
};

static const std::unordered_map<signature_id, std::string> internal_map_of_signature_methods =
{
    {{encryption::dsa, deep::cryptography::cryptographic_hash::algorithm::sha1}, "http://www.w3.org/2000/09/xmldsig#dsa-sha1"},
    {{encryption::dsa, deep::cryptography::cryptographic_hash::algorithm::sha256}, "http://www.w3.org/2009/xmldsig11#dsa-sha256"},

    {{encryption::rsa, deep::cryptography::cryptographic_hash::algorithm::sha1}, "http://www.w3.org/2000/09/xmldsig#rsa-sha1"},
    {{encryption::rsa, deep::cryptography::cryptographic_hash::algorithm::sha224}, "http://www.w3.org/2001/04/xmldsig-more#rsa-sha224"},
    {{encryption::rsa, deep::cryptography::cryptographic_hash::algorithm::sha256}, "http://www.w3.org/2001/04/xmldsig-more#rsa-sha256"},
    {{encryption::rsa, deep::cryptography::cryptographic_hash::algorithm::sha384}, "http://www.w3.org/2001/04/xmldsig-more#rsa-sha384"},
    {{encryption::rsa, deep::cryptography::cryptographic_hash::algorithm::sha512}, "http://www.w3.org/2001/04/xmldsig-more#rsa-sha512"},

    {{encryption::ecdsa, deep::cryptography::cryptographic_hash::algorithm::sha1}, "http://www.w3.org/2001/04/xmldsig-more#ecdsa-sha1"},
    {{encryption::ecdsa, deep::cryptography::cryptographic_hash::algorithm::sha224}, "http://www.w3.org/2001/04/xmldsig-more#ecdsa-sha224"},
    {{encryption::ecdsa, deep::cryptography::cryptographic_hash::algorithm::sha256}, "http://www.w3.org/2001/04/xmldsig-more#ecdsa-sha256"},
    {{encryption::ecdsa, deep::cryptography::cryptographic_hash::algorithm::sha384}, "http://www.w3.org/2001/04/xmldsig-more#ecdsa-sha384"},
    {{encryption::ecdsa, deep::cryptography::cryptographic_hash::algorithm::sha512}, "http://www.w3.org/2001/04/xmldsig-more#ecdsa-sha512"},
};

deep::cryptography::xml::method::signature::signature() = default;
deep::cryptography::xml::method::signature::signature(const signature &) = default;
deep::cryptography::xml::method::signature::signature(signature &&) = default;
deep::cryptography::xml::method::signature::~signature() = default;

std::string deep::cryptography::xml::method::signature::get_identifier() const
{
    auto it = internal_map_of_signature_methods.find(signature_id{this->impl_->signature_id_.encryption_, this->impl_->signature_id_.hash_algorithm_});

    if(it != internal_map_of_signature_methods.end())
        return it->second;

    return {};
}

deep::cryptography::xml::method::signature deep::cryptography::xml::method::signature::from_identifier(const std::string &identifier, deepfw::core::result_status &rs)
{
    deep::cryptography::xml::method::signature s;

    auto it = std::find_if(internal_map_of_signature_methods.begin(), internal_map_of_signature_methods.end(), [&identifier](const auto &value) {
        return value.second == identifier;
    });

    if(it == internal_map_of_signature_methods.end()) {
        rs = deep::cryptography::xml::result_status_code::method::identificador_nao_encontrado;
        rs.set_argument("identificador", identifier);
        return {};
    }

    s.impl_->signature_id_ = it->first;

    return s;
}

deep::cryptography::xml::method::signature deep::cryptography::xml::method::signature::from_rsa(const deep::cryptography::cryptographic_hash::algorithm hash_algorithm)
{
    deep::cryptography::xml::method::signature s;
    s.impl_->signature_id_ = {encryption::rsa, hash_algorithm};
    return s;
}

deepfw::core::byte_array deep::cryptography::xml::method::signature::execute(const deepfw::cryptography::evp_private_key &private_key, const deepfw::core::byte_array &message, deepfw::core::result_status &rs) const
{
    deep::cryptography::cryptographic_system c = deep::cryptography::cryptographic_system::from_algorithm(deep::cryptography::cryptographic_system::algorithm::rsa,
                                                                                                          deep::cryptography::cryptographic_hash::algorithm::sha1,
                                                                                                          private_key,
                                                                                                          rs);

    if(rs.has_failed())
        return {};

    c.update(message, rs);
    if(rs.has_failed())
        return {};

    return c.finish(rs);
}

deep::cryptography::xml::method::signature& deep::cryptography::xml::method::signature::operator=(const deep::cryptography::xml::method::signature &) = default;
deep::cryptography::xml::method::signature& deep::cryptography::xml::method::signature::operator=(deep::cryptography::xml::method::signature &&) = default;
