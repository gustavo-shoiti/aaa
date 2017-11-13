#ifndef __DEEPFW_CRYPTOGRAPHY_X509_CERTIFICATE_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_X509_CERTIFICATE_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"
#include "deepfw/cryptography/encoding.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/datetime.hpp"
#include "deepfw/core/result_status.hpp"
#include "deepfw/core/optional.hpp"


#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {

class x509_certificate;

DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC deepfw::core::optional<deepfw::cryptography::x509_certificate> load_x509_certificate(deepfw::cryptography::encoding encoding, const deepfw::core::byte_array &bytes_x509_certificate, deepfw::core::result_status &status);
DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC deepfw::core::optional<deepfw::core::byte_array> save_x509_certificate(deepfw::cryptography::encoding encoding, const deepfw::cryptography::x509_certificate &x509_certificate, deepfw::core::result_status &status);


class DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC x509_certificate {

    DEEPFW_DECLARE_PIMPL(x509_certificate)

public:
    x509_certificate(const deepfw::cryptography::x509_certificate &);
    x509_certificate(deepfw::cryptography::x509_certificate &&);
    ~x509_certificate();

    deepfw::core::datetime get_not_after();
    deepfw::core::datetime get_not_before();

private:
    x509_certificate();

    friend deepfw::core::optional<deepfw::cryptography::x509_certificate> deepfw::cryptography::load_x509_certificate(deepfw::cryptography::encoding encoding, const deepfw::core::byte_array &bytes_x509_certificate, deepfw::core::result_status &status);
    friend deepfw::core::optional<deepfw::core::byte_array> save_x509_certificate(deepfw::cryptography::encoding encoding, const deepfw::cryptography::x509_certificate &x509_certificate, deepfw::core::result_status &status);
};

} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_X509_CERTIFICATE_HPP_INCLUDED */
