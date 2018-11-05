#include "deep/cryptography/detail/openssl/evp_pkey_type.hpp"

#include <openssl/evp.h>

deep::cryptography::evp_private_key::type deep::cryptography::detail::openssl::to_type(int type) noexcept
{
    switch (EVP_PKEY_type(type)) {
    case EVP_PKEY_RSA: return deep::cryptography::evp_private_key::type::rsa;
    case EVP_PKEY_DSA: return deep::cryptography::evp_private_key::type::dsa;
    case EVP_PKEY_DH:  return deep::cryptography::evp_private_key::type::dh;
    case EVP_PKEY_EC:  return deep::cryptography::evp_private_key::type::ec;
    }

    deep::core::show_message_and_exit("Não foi possível identificar o tipo da chave pela função EVP_PKEY_type()", 1);
}

int deep::cryptography::detail::openssl::to_type(deep::cryptography::evp_private_key::type type) noexcept
{
    switch(type) {
    case deep::cryptography::evp_private_key::type::rsa: return EVP_PKEY_RSA;
    case deep::cryptography::evp_private_key::type::dsa: return EVP_PKEY_DSA;
    case deep::cryptography::evp_private_key::type::dh:  return EVP_PKEY_DH;
    case deep::cryptography::evp_private_key::type::ec:  return EVP_PKEY_EC;
    }

    deep::core::show_message_and_exit("Não foi possível identificar o tipo da chave pelo enum 'deep::cryptography::evp_private_key::type'", 1);
}
