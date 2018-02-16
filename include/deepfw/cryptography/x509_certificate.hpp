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

class DEEPBASE_CRYPTOGRAPHYLIBRARY_CLASS_VISIBILITY x509_certificate {

    DEEPFW_DECLARE_PIMPL(x509_certificate)

public:
    x509_certificate(const deepfw::cryptography::x509_certificate &);
    x509_certificate(deepfw::cryptography::x509_certificate &&);
    ~x509_certificate();

    static deepfw::cryptography::x509_certificate from_byte_array(deepfw::cryptography::encoding encoding, const deepfw::core::byte_array &bytes_x509_certificate, deepfw::core::result_status &rs);
    deepfw::core::byte_array to_byte_array(deepfw::cryptography::encoding encoding, deepfw::core::result_status &rs) const;

    deepfw::core::datetime get_not_after();
    deepfw::core::datetime get_not_before();

private:
    x509_certificate();
};

} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_X509_CERTIFICATE_HPP_INCLUDED */
