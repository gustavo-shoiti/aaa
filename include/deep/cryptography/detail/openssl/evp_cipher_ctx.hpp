#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVPCIPHERCTX_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVPCIPHERCTX_HPP_INCLUDED

#include "deep/cryptography/config.h"
#include <openssl/ossl_typ.h>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN evp_cipher_ctx
{
public:
    explicit evp_cipher_ctx(EVP_CIPHER_CTX *&&evp_cipher_ctx) noexcept;
    evp_cipher_ctx(const deep::cryptography::detail::openssl::evp_cipher_ctx &) = delete;
    evp_cipher_ctx(deep::cryptography::detail::openssl::evp_cipher_ctx &&) noexcept;
    ~evp_cipher_ctx();

    EVP_CIPHER_CTX *get() const noexcept;

    evp_cipher_ctx& operator=(const evp_cipher_ctx &other) = delete;
    evp_cipher_ctx& operator=(evp_cipher_ctx &&other) noexcept;

private:
    EVP_CIPHER_CTX *EVP_CIPHER_CTX_ptr_;
};

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVPCIPHERCTX_HPP_INCLUDED */
