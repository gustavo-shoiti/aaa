#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"

#include "deepfw/core/binary_encoding.hpp"

#include <openssl/rsa.h>
#include <openssl/dsa.h>
#include <openssl/ec.h>
#include <openssl/pem.h>

namespace  {

/// função com alta taxa de erro
inline EVP_PKEY * env_pkey_dup(EVP_PKEY * evp_pkey)
{
    EVP_PKEY * evp_pkey_dup = EVP_PKEY_new();

    if(evp_pkey == nullptr)
        return nullptr;

    if(EVP_PKEY_type(evp_pkey->type) == EVP_PKEY_RSA) {

        RSA * rsa = EVP_PKEY_get1_RSA(evp_pkey);
        EVP_PKEY_set1_RSA(evp_pkey_dup, rsa);
        RSA_free(rsa);

    } else if(EVP_PKEY_type(evp_pkey->type) == EVP_PKEY_DSA) {

        DSA * dsa = EVP_PKEY_get1_DSA(evp_pkey);
        EVP_PKEY_set1_DSA(evp_pkey_dup, dsa);
        DSA_free(dsa);

    } else if(EVP_PKEY_type(evp_pkey->type) == EVP_PKEY_DH) {

        DH * dh = EVP_PKEY_get1_DH(evp_pkey);
        EVP_PKEY_set1_DH(evp_pkey_dup, dh);
        DH_free(dh);

    } else if(EVP_PKEY_type(evp_pkey->type) == EVP_PKEY_EC) {

        EC_KEY * ec = EVP_PKEY_get1_EC_KEY(evp_pkey);
        EVP_PKEY_set1_EC_KEY(evp_pkey_dup, ec);
        EC_KEY_free(ec);

    }

    return evp_pkey_dup;
}

}

deepfw::cryptography::detail::openssl::evp_pkey::evp_pkey(EVP_PKEY *&&evp_pkey) noexcept
{
    this->EVP_PKEY_ptr_ = evp_pkey;
    evp_pkey = nullptr;
}

deepfw::cryptography::detail::openssl::evp_pkey::~evp_pkey()
{
    /* https://www.openssl.org/docs/man1.1.0/crypto/EVP_PKEY_free.html */
    /* se this->EVP_PKEY_ptr_ for nullptr, nada será feito */
    /* ocorrerá casos em que isto irá acontecer devido ao construtor de move */
    EVP_PKEY_free(this->EVP_PKEY_ptr_);
}

deepfw::cryptography::detail::openssl::evp_pkey::evp_pkey(const deepfw::cryptography::detail::openssl::evp_pkey &other)
{
    this->EVP_PKEY_ptr_ = env_pkey_dup(other.EVP_PKEY_ptr_);
}

deepfw::cryptography::detail::openssl::evp_pkey::evp_pkey(deepfw::cryptography::detail::openssl::evp_pkey &&other) noexcept
{
    this->EVP_PKEY_ptr_ = other.EVP_PKEY_ptr_;
    other.EVP_PKEY_ptr_ = nullptr;
}

EVP_PKEY * deepfw::cryptography::detail::openssl::evp_pkey::get() const noexcept
{
    return this->EVP_PKEY_ptr_;
}

deepfw::core::byte_array deepfw::cryptography::detail::openssl::evp_pkey::to_der(deepfw::core::result_status &status) const
{
    unsigned char *buffer = nullptr;
    unsigned char **x509_buffer = &buffer;

    int size = i2d_PrivateKey(this->EVP_PKEY_ptr_, x509_buffer);

    if(size == 0) {
        status.set_argument("", "");
        return {};
    }

    deepfw::core::byte_array byte_array(&x509_buffer[0][0], &x509_buffer[0][size]);

    OPENSSL_free(buffer);

    return byte_array;
}

deepfw::core::byte_array deepfw::cryptography::detail::openssl::evp_pkey::to_pem(deepfw::core::result_status &status) const
{
    auto der = this->to_der(status);

    if(!status.has_succedded())
        return {};

    if(der.empty())
        return {};

    std::string str = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, der);
    return deepfw::core::byte_array(str.begin(), str.end());
}
