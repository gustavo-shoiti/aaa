#ifndef __DEEP_CRYPTOGRAPHY_XML_METHOD_SIGNATURE_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_METHOD_SIGNATURE_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"

#include "deepfw/cryptography/cryptographic_hash.hpp"
#include "deepfw/cryptography/evp_private_key.hpp"

#include "deepfw/core/result_status.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC signature
{
public:
    signature(const signature &other);
    signature(signature &&other);
    ~signature();

    std::string get_identifier() const;

    static signature from_identifier(const std::string &identifier, deepfw::core::result_status &rs);
    static signature from_rsa(deep::cryptography::cryptographic_hash::algorithm hash_algorithm);
    ///static signature from_dsa();
    ///static signature from_ecdsa();

    deepfw::core::byte_array execute(const deepfw::cryptography::evp_private_key &private_key, const deepfw::core::byte_array &message, deepfw::core::result_status &rs) const;

    signature& operator=(const signature &other);
    signature& operator=(signature &&other);

private:
    struct data;
    signature();
    deepfw::core::pimpl::container<data> impl_;
};

} /* method */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_METHOD_SIGNATURE_HPP_INCLUDED */
