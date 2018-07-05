#ifndef __DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVP_MD_CTX_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVP_MD_CTX_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"
#include <openssl/ossl_typ.h>

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

class DEEPFW_CRYPTOGRAPHYLIBRARY_PRIVATE evp_md_ctx
{
public:
    explicit evp_md_ctx(EVP_MD_CTX *&&evp_md_ctx) noexcept;
    evp_md_ctx(const deep::cryptography::detail::openssl::evp_md_ctx &);
    evp_md_ctx(deep::cryptography::detail::openssl::evp_md_ctx &&) noexcept;
    ~evp_md_ctx();

    EVP_MD_CTX * get() const noexcept;

    evp_md_ctx& operator=(const evp_md_ctx &other);
    evp_md_ctx& operator=(evp_md_ctx &&other) noexcept;

private:
    evp_md_ctx() noexcept;

    EVP_MD_CTX * EVP_MD_CTX_ptr_;
};

} /* openssl */
} /* detail */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVP_MD_CTX_HPP_INCLUDED */
