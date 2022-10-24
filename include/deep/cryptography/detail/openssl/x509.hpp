#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_X509_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_X509_HPP_INCLUDED

#include "deep/cryptography/config.h"

#include "deep/core/result/stack.hpp"
#include "deep/core/byte_array.hpp"
#include "deep/core/pimpl.hpp"

#include "deep/launcher/openssl/functions.hpp"

#include <map>
#include <string>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN x509 {
public:
    explicit x509(X509 *&&) noexcept;
    ~x509();
    x509(deep::cryptography::detail::openssl::x509 &&) noexcept;
    x509(const deep::cryptography::detail::openssl::x509 &) noexcept;
    x509& operator=(deep::cryptography::detail::openssl::x509 &&) noexcept;
    x509& operator=(const deep::cryptography::detail::openssl::x509 &) noexcept;

    deep::core::byte_array to_der(deep::core::result::stack &rs) const;
    deep::core::byte_array to_pem(deep::core::result::stack &rs) const;

    std::multimap<std::string, std::string> parse_oids(deep::core::result::stack &rs) const;

    const ASN1_TIME *get_not_after() const;
    const ASN1_TIME *get_not_before() const;

private:
    X509 * x509_ptr_;
};

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_X509_HPP_INCLUDED */
