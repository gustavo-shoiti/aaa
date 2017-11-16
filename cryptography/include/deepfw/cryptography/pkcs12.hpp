#ifndef __DEEPFW_CRYPTOGRAPHY_PKCS12_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_PKCS12_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"

#include "deepfw/cryptography/x509_certificate.hpp"
#include "deepfw/cryptography/evp_private_key.hpp"

#include "deepfw/core/optional.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {

class pkcs12;

DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC deepfw::core::optional<deepfw::cryptography::pkcs12> load_pkcs12(const deepfw::core::byte_array &pkcs12, const std::string &password, deepfw::core::result_status &status);

class DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC pkcs12
{
    DEEPFW_DECLARE_PIMPL(pkcs12)

public:
    pkcs12(const deepfw::cryptography::pkcs12 &);
    pkcs12(deepfw::cryptography::pkcs12 &&);
    ~pkcs12();

    deepfw::cryptography::x509_certificate get_certificate() const;
    deepfw::cryptography::evp_private_key get_evp_private_key() const;
    std::vector<deepfw::cryptography::x509_certificate> get_ca() const;

private:
    pkcs12();

    friend deepfw::core::optional<deepfw::cryptography::pkcs12> load_pkcs12(const deepfw::core::byte_array &pkcs12, const std::string &password, deepfw::core::result_status &status);
};

} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_PKCS12_HPP_INCLUDED */
