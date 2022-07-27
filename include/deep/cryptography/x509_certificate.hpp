#ifndef DEEP_CRYPTOGRAPHY_X509CERTIFICATE_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_X509CERTIFICATE_HPP_INCLUDED

#include "deep/cryptography/config.h"
#include "deep/cryptography/encoding.hpp"

#include "deep/core/byte_array.hpp"
#include "deep/core/datetime.hpp"
#include "deep/core/optional.hpp"
#include "deep/core/result/stack.hpp"

#include <string>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS x509_certificate
{
public:
    enum class oid {
        nome_pj,  // 2.16.76.1.3.2
        cnpj,     // 2.16.76.1.3.3
        dados_pj, // 2.16.76.1.3.4
        cei_pj    // 2.16.76.1.3.7
    };

    ~x509_certificate();
//    x509_certificate(x509_certificate &&) noexcept;
    x509_certificate(const x509_certificate &);
//    x509_certificate &operator=(x509_certificate &&other) noexcept;
    x509_certificate &operator=(const x509_certificate &other);

    static deep::cryptography::x509_certificate from_byte_array(deep::cryptography::encoding encoding, const deep::core::byte_array &bytes_x509_certificate, deep::core::result::stack &rs);
    deep::core::byte_array to_byte_array(deep::cryptography::encoding encoding, deep::core::result::stack &rs) const;

    deep::core::datetime get_not_after() const;
    deep::core::datetime get_not_before() const;
    deep::core::optional<std::string> find_oid(x509_certificate::oid oid) const;

private:
    x509_certificate();

    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_X509CERTIFICATE_HPP_INCLUDED */
