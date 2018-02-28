#include "deepfw/cryptography/detail/openssl/evp_pkey_type.hpp"

#include <openssl/evp.h>

deepfw::cryptography::evp_private_key::type deepfw::cryptography::detail::openssl::to_type(int type) noexcept
{
    switch (EVP_PKEY_type(type)) {
    case EVP_PKEY_RSA: return deepfw::cryptography::evp_private_key::type::rsa;
    case EVP_PKEY_DSA: return deepfw::cryptography::evp_private_key::type::dsa;
    case EVP_PKEY_DH:  return deepfw::cryptography::evp_private_key::type::dh;
    case EVP_PKEY_EC:  return deepfw::cryptography::evp_private_key::type::ec;
    }

    // FIXME: unreachable
    return {};
}

int deepfw::cryptography::detail::openssl::to_type(deepfw::cryptography::evp_private_key::type type) noexcept
{
    switch(type) {
    case deepfw::cryptography::evp_private_key::type::rsa: return EVP_PKEY_RSA;
    case deepfw::cryptography::evp_private_key::type::dsa: return EVP_PKEY_DSA;
    case deepfw::cryptography::evp_private_key::type::dh:  return EVP_PKEY_DH;
    case deepfw::cryptography::evp_private_key::type::ec:  return EVP_PKEY_EC;
    }

    // FIXME: unreachable
    return {};
}
