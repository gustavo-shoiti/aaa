#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_CRYPTOGRAPHIC_SYSTEM_HPP_INCLUDE
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_CRYPTOGRAPHIC_SYSTEM_HPP_INCLUDE

#include "deep/cryptography/config.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey.hpp"
#include "deep/cryptography/detail/openssl/evp_md_ctx.hpp"
#include "deep/core/result_status.hpp"
#include "deep/core/byte_array.hpp"

#include "deep/cryptography/cryptographic_hash.hpp"
#include "deep/cryptography/cryptographic_system.hpp"

#include <openssl/ossl_typ.h>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

class DEEP_CRYPTOGRAPHYLIBRARY_PRIVATE cryptographic_system
{
public:
    cryptographic_system(deep::cryptography::detail::openssl::evp_md_ctx &&evp_md_ctx, deep::cryptography::detail::openssl::evp_pkey &&evp_pkey);
    cryptographic_system(const cryptographic_system &other);
    cryptographic_system(cryptographic_system &&other) noexcept;
    ~cryptographic_system();

    static cryptographic_system initialize(deep::cryptography::cryptographic_system::algorithm system,
                                           deep::cryptography::cryptographic_hash::algorithm hash,
                                           const deep::cryptography::evp_private_key &private_key,
                                           deep::core::result_status &rs);

    void update(const std::string &data, deep::core::result_status &rs);
    void update(const deep::core::byte_array &data, deep::core::result_status &rs);
    void update(const unsigned char * data, std::size_t size, deep::core::result_status &rs);

    deep::core::byte_array finish(deep::core::result_status &rs) const;

    cryptographic_system& operator=(const cryptographic_system &other);
    cryptographic_system& operator=(cryptographic_system &&other) noexcept;

private:
    cryptographic_system();
    deep::cryptography::detail::openssl::evp_pkey evp_pkey_;
    deep::cryptography::detail::openssl::evp_md_ctx evp_md_ctx_;
};

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_CRYPTOGRAPHIC_SYSTEM_HPP_INCLUDE */
