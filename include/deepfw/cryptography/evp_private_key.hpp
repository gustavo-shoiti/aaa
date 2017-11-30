#ifndef __DEEPFW_CRYPTOGRAPHY_EVP_PRIVATE_KEY_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_EVP_PRIVATE_KEY_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"
#include "deepfw/cryptography/encoding.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/result_status.hpp"
#include "deepfw/core/optional.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {

class evp_private_key;


class DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC evp_private_key {

    DEEPFW_DECLARE_PIMPL(evp_private_key)

public:
    enum class type {
        rsa,
        dsa,
        dh,
        ec
    };

    evp_private_key(const deepfw::cryptography::evp_private_key &);
    evp_private_key(deepfw::cryptography::evp_private_key &&);
    ~evp_private_key();

    deepfw::core::optional<deepfw::cryptography::evp_private_key::type> get_type() const;

private:
    evp_private_key();

    friend deepfw::core::optional<deepfw::cryptography::evp_private_key> load_evp_private_key(deepfw::cryptography::encoding encoding, const deepfw::core::byte_array &bytes_certificate, deepfw::cryptography::evp_private_key::type type, deepfw::core::result_status &status);
    friend deepfw::core::optional<deepfw::core::byte_array> save_evp_private_key(deepfw::cryptography::encoding encoding, const deepfw::cryptography::evp_private_key &evp_private_key, deepfw::core::result_status &status);
};

DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC deepfw::core::optional<deepfw::cryptography::evp_private_key> load_evp_private_key(deepfw::cryptography::encoding encoding, const deepfw::core::byte_array &bytes_certificate, deepfw::cryptography::evp_private_key::type type, deepfw::core::result_status &status);
DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC deepfw::core::optional<deepfw::core::byte_array> save_evp_private_key(deepfw::cryptography::encoding encoding, const deepfw::cryptography::evp_private_key &evp_private_key, deepfw::core::result_status &status);

} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_EVP_PRIVATE_KEY_HPP_INCLUDED */
