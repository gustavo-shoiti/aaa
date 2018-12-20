#ifndef DEEP_CRYPTOGRAPHY_X509CERTIFICATE_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_X509CERTIFICATE_HPP_INCLUDED

#include "deep/cryptography/config.hpp"
#include "deep/cryptography/encoding.hpp"

#include "deep/core/byte_array.hpp"
#include "deep/core/datetime.hpp"
#include "deep/core/result/status.hpp"
#include "deep/core/optional.hpp"


#include <string>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS x509_certificate
{
public:
    ~x509_certificate();
    x509_certificate(x509_certificate &&) noexcept;
    x509_certificate(const x509_certificate &);
    x509_certificate &operator=(x509_certificate &&other) noexcept;
    x509_certificate &operator=(const x509_certificate &other);

    static deep::cryptography::x509_certificate from_byte_array(deep::cryptography::encoding encoding, const deep::core::byte_array &bytes_x509_certificate, deep::core::result::status &rs);
    deep::core::byte_array to_byte_array(deep::cryptography::encoding encoding, deep::core::result::status &rs) const;

    deep::core::datetime get_not_after(deep::core::result::status &rs) const;
    deep::core::datetime get_not_before(deep::core::result::status &rs) const;

private:
    x509_certificate();

    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_X509CERTIFICATE_HPP_INCLUDED */
