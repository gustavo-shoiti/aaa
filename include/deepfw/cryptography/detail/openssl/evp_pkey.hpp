#ifndef __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_EVP_PKEY_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_EVP_PKEY_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"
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

    EVP_PKEY * get() const noexcept;

    deepfw::core::byte_array to_der(deepfw::core::result_status &status) const;
    deepfw::core::byte_array to_pem(deepfw::core::result_status &status) const;

private:
    EVP_PKEY * EVP_PKEY_ptr_;
};

} /* openssl */
} /* detail */
} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_EVP_PKEY_HPP_INCLUDED */
