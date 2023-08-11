#ifndef DEEP_CRYPTOGRAPHY_XML_METHOD_SIGNATURE_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_METHOD_SIGNATURE_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"

#include "deep/cryptography/cryptographic_hash.hpp"
#include "deep/cryptography/evp_private_key.hpp"

#include "deep/core/result/stack.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS signature
{
public:
    struct pimpl_allocator_type;

    signature(const signature &other);
    signature(signature &&other) noexcept;
    ~signature();

    std::string get_identifier() const;

    static signature from_identifier(const std::string &identifier, deep::core::result::stack &rs);
    static signature from_rsa(deep::cryptography::cryptographic_hash::algorithm hash_algorithm);
    ///static signature from_dsa();
    ///static signature from_ecdsa();

    deep::core::byte_array execute(const deep::cryptography::evp_private_key &private_key, const deep::core::byte_array &message, deep::core::result::stack &rs) const;

    signature& operator=(const signature &other);
    signature& operator=(signature &&other) noexcept;

    void swap(signature &other) noexcept;

private:
    signature();
    deep::core::pimpl::storage<signature> impl_;
};

} /* method */
} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_METHOD_SIGNATURE_HPP_INCLUDED */
