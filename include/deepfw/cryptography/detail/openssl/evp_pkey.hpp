#ifndef __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_EVP_PKEY_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_EVP_PKEY_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"
#include "deepfw/cryptography/evp_private_key.hpp"
#include "deepfw/core/result_status.hpp"
#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/optional.hpp"
#include "deepfw/core/pimpl.hpp"

#include "deep/launcher/openssl/functions.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {
namespace detail {
namespace openssl {

class evp_pkey
{
public:
    explicit evp_pkey(EVP_PKEY *&&) noexcept;
    evp_pkey(const deepfw::cryptography::detail::openssl::evp_pkey &);
    evp_pkey(deepfw::cryptography::detail::openssl::evp_pkey &&) noexcept;
    ~evp_pkey();

    static evp_pkey from_der(const deepfw::core::byte_array &bytes, deepfw::cryptography::evp_private_key::type type, deepfw::core::result_status &rs);
    static evp_pkey from_evp_private_key(const deepfw::cryptography::evp_private_key &evp_private_key, deepfw::core::result_status &rs);

    EVP_PKEY * get() const noexcept;

    deepfw::core::byte_array to_der(deepfw::core::result_status &status) const;
    deepfw::core::byte_array to_pem(deepfw::core::result_status &status) const;

    evp_pkey& operator=(const evp_pkey &other);
    evp_pkey& operator=(evp_pkey &&other) noexcept;

private:
    evp_pkey();

    EVP_PKEY * EVP_PKEY_ptr_;
};

} /* openssl */
} /* detail */
} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_EVP_PKEY_HPP_INCLUDED */
