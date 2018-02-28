#ifndef __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_X509_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_X509_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"
#include "deepfw/core/result_status.hpp"
#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/pimpl.hpp"

#include "deep/launcher/openssl/functions.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {
namespace detail {
namespace openssl {

class x509 {
public:
    explicit x509(X509 *&&) noexcept;
    x509(const deepfw::cryptography::detail::openssl::x509 &) noexcept;
    x509(deepfw::cryptography::detail::openssl::x509 &&) noexcept;
    ~x509();

    deepfw::core::byte_array to_der(deepfw::core::result_status &rs) const;
    deepfw::core::byte_array to_pem(deepfw::core::result_status &rs) const;

    ASN1_TIME * get_not_after();
    ASN1_TIME * get_not_before();

private:
    X509 * x509_ptr_;
};

} /* openssl */
} /* detail */
} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_X509_HPP_INCLUDED */
