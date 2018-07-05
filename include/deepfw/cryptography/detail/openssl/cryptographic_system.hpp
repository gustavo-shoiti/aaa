#ifndef __DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_CRYPTOGRAPHIC_SYSTEM_HPP_INCLUDE
#define __DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_CRYPTOGRAPHIC_SYSTEM_HPP_INCLUDE

#include "deepfw/cryptography/detail/config.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"
#include "deepfw/cryptography/detail/openssl/evp_md_ctx.hpp"
#include "deepfw/core/result_status.hpp"
#include "deepfw/core/byte_array.hpp"

#include "deepfw/cryptography/cryptographic_hash.hpp"
#include "deepfw/cryptography/cryptographic_system.hpp"

#include <openssl/ossl_typ.h>

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

class DEEPFW_CRYPTOGRAPHYLIBRARY_PRIVATE cryptographic_system
{
public:
    cryptographic_system(deep::cryptography::detail::openssl::evp_md_ctx &&evp_md_ctx, deepfw::cryptography::detail::openssl::evp_pkey &&evp_pkey);
    cryptographic_system(const cryptographic_system &other);
    cryptographic_system(cryptographic_system &&other) noexcept;
    //~cryptographic_system();

    static cryptographic_system initialize(deep::cryptography::cryptographic_system::algorithm system,
                                           deep::cryptography::cryptographic_hash::algorithm hash,
                                           const deepfw::cryptography::evp_private_key &private_key,
                                           deepfw::core::result_status &rs);

    void update(const std::string &data, deepfw::core::result_status &rs);
    void update(const deepfw::core::byte_array &data, deepfw::core::result_status &rs);
    void update(const unsigned char * data, std::size_t size, deepfw::core::result_status &rs);

    deepfw::core::byte_array finish(deepfw::core::result_status &rs) const;

    cryptographic_system& operator=(const cryptographic_system &other);
    cryptographic_system& operator=(cryptographic_system &&other) noexcept;

private:
    cryptographic_system();
    deepfw::cryptography::detail::openssl::evp_pkey evp_pkey_;
    deep::cryptography::detail::openssl::evp_md_ctx evp_md_ctx_;
};

} /* openssl */
} /* detail */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_CRYPTOGRAPHIC_SYSTEM_HPP_INCLUDE */
