#ifndef DEEP_CRYPTOGRAPHY_PKCS12_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_PKCS12_HPP_INCLUDED

#include "deep/cryptography/config.h"
#include "deep/cryptography/x509_certificate.hpp"
#include "deep/cryptography/evp_private_key.hpp"

#include "deep/core/optional.hpp"

#include <vector>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS pkcs12
{
public:
    struct pimpl_allocator_type;

    ~pkcs12();
    pkcs12(pkcs12 &&) noexcept;
    pkcs12(const pkcs12 &);
    pkcs12& operator=(pkcs12 &&) noexcept;
    pkcs12& operator=(const pkcs12 &);

    deep::cryptography::x509_certificate get_certificate() const;
    deep::cryptography::evp_private_key get_evp_private_key() const;
    std::vector<deep::cryptography::x509_certificate> get_ca() const;

    static deep::cryptography::pkcs12 from_byte_array(const deep::core::byte_array &pkcs12, const std::string &password, deep::core::result::stack &rs);

    void swap(pkcs12 &other) noexcept;

private:
    pkcs12();

    deep::core::pimpl::storage<pkcs12> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_PKCS12_HPP_INCLUDED */
