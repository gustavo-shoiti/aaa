#include "deep/cryptography/xml/method/signature.hpp"
#include "deep/cryptography/xml/result_category.hpp"

#include "deep/cryptography/cryptographic_system.hpp"
#include "deep/core/propagate_const.hpp"

#include <unordered_map>
#include <algorithm>

namespace {

enum class encryption : int {
    rsa,
    dsa,
    ecdsa
};

}

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN signature_id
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

template <>
struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN hash<signature_id>
{
    typedef signature_id argument_type;
    typedef unsigned int result_type;
    result_type operator()(argument_type const& s) const
    {
        return s.generate_hash_key();
    }
};

} /* std */

namespace {

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN signature_data
{
    signature_data() = default;
    signature_data(const signature_data &) = default;
    signature_data(signature_data &&) = default;
    ~signature_data() = default;
    signature_data& operator=(const signature_data &) = default;
    signature_data& operator=(signature_data &&) = default;

    signature_id signature_id_;
};

}

struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_HIDDEN deep::cryptography::xml::method::signature::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<signature_data *>;

    static auto &get_storage(deep::cryptography::xml::method::signature *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::xml::method::signature *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::xml::method::signature::signature()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::xml::method::signature::signature(const deep::cryptography::xml::method::signature &other)
    : signature()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new signature_data(*p_other.get());
    }
}

deep::cryptography::xml::method::signature::signature(deep::cryptography::xml::method::signature &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::xml::method::signature::~signature()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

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

std::string deep::cryptography::xml::method::signature::get_identifier() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    auto it = internal_map_of_signature_methods.find(signature_id{p->signature_id_.encryption_, p->signature_id_.hash_algorithm_});

    if(it != internal_map_of_signature_methods.end())
        return it->second;

    return {};
}

deep::cryptography::xml::method::signature deep::cryptography::xml::method::signature::from_identifier(const std::string &identifier, deep::core::result::stack &rs)
{
    deep::cryptography::xml::method::signature s;

    auto &sp = deep::core::pimpl::get(&s);
    if (sp == nullptr)
        sp = new signature_data;

    auto it = std::find_if(internal_map_of_signature_methods.begin(), internal_map_of_signature_methods.end(), [&identifier](const auto &value) {
        return value.second == identifier;
    });

    if(it == internal_map_of_signature_methods.end()) {
        rs.assign(deep::cryptography::xml::method_result_code::identifier_not_found_t(), identifier);
        return {};
    }

    sp->signature_id_ = it->first;

    return s;
}

deep::cryptography::xml::method::signature deep::cryptography::xml::method::signature::from_rsa(const deep::cryptography::cryptographic_hash::algorithm hash_algorithm)
{
    deep::cryptography::xml::method::signature s;
    auto &sp = deep::core::pimpl::get(&s);
    if (sp == nullptr)
        sp = new signature_data;

    sp->signature_id_ = {encryption::rsa, hash_algorithm};
    return s;
}

deep::core::byte_array deep::cryptography::xml::method::signature::execute(const deep::cryptography::evp_private_key &private_key, const deep::core::byte_array &message, deep::core::result::stack &rs) const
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

deep::cryptography::xml::method::signature &deep::cryptography::xml::method::signature::operator=(const deep::cryptography::xml::method::signature &other)
{
    deep::cryptography::xml::method::signature(other).swap(*this);
    return *this;
}

deep::cryptography::xml::method::signature &deep::cryptography::xml::method::signature::operator=(deep::cryptography::xml::method::signature &&other) noexcept
{
    deep::cryptography::xml::method::signature(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::xml::method::signature::swap(deep::cryptography::xml::method::signature &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
