#ifndef DEEP_CRYPTOGRAPHY_X509CERTIFICATE_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_X509CERTIFICATE_HPP_INCLUDED

#include "deep/cryptography/config.h"
#include "deep/cryptography/encoding.hpp"
#include "deep/cryptography/oid.hpp"

#include "deep/core/byte_array.hpp"
#include "deep/core/datetime.hpp"
#include "deep/core/optional.hpp"
#include "deep/core/result/stack.hpp"

#include <string>
#include <vector>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS x509_certificate
{
public:
    struct pimpl_allocator_type;

    ~x509_certificate();
    //x509_certificate(x509_certificate &&) noexcept;
    x509_certificate(const x509_certificate &);
    //x509_certificate &operator=(x509_certificate &&other) noexcept;
    x509_certificate &operator=(const x509_certificate &other);

    static deep::cryptography::x509_certificate from_byte_array(deep::cryptography::encoding encoding, const deep::core::byte_array &bytes_x509_certificate, deep::core::result::stack &rs);
    deep::core::byte_array to_byte_array(deep::cryptography::encoding encoding, deep::core::result::stack &rs) const;

    std::string find_first_oid(const deep::cryptography::oid &oid) const;
    std::vector<std::string> find_oid(const deep::cryptography::oid &oid) const;

    deep::core::datetime get_not_after() const;
    deep::core::datetime get_not_before() const;

    void swap(x509_certificate &other) noexcept;

private:
    x509_certificate();

    deep::core::pimpl::storage<x509_certificate> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_X509CERTIFICATE_HPP_INCLUDED */
