#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVPPKEY_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVPPKEY_HPP_INCLUDED

#include "deep/cryptography/config.hpp"
#include "deep/cryptography/evp_private_key.hpp"
#include "deep/core/result/status.hpp"
#include "deep/core/byte_array.hpp"
#include "deep/core/optional.hpp"
#include "deep/core/pimpl.hpp"

#include "deep/launcher/openssl/functions.hpp"

#include <string>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN evp_pkey
{
public:
    explicit evp_pkey(EVP_PKEY *&&) noexcept;
    ~evp_pkey();
    evp_pkey(deep::cryptography::detail::openssl::evp_pkey &&) noexcept;
    evp_pkey(const deep::cryptography::detail::openssl::evp_pkey &);
    evp_pkey& operator=(evp_pkey &&other) noexcept;
    evp_pkey& operator=(const evp_pkey &other);

    static evp_pkey from_der(const deep::core::byte_array &bytes, deep::cryptography::evp_private_key::type type, deep::core::result::status &rs);
    static evp_pkey from_evp_private_key(const deep::cryptography::evp_private_key &evp_private_key, deep::core::result::status &rs);

    EVP_PKEY * get() const noexcept;

    deep::core::byte_array to_der(deep::core::result::status &status) const;
    deep::core::byte_array to_pem(deep::core::result::status &status) const;

private:
    evp_pkey();

    EVP_PKEY * EVP_PKEY_ptr_;
};

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVPPKEY_HPP_INCLUDED */
