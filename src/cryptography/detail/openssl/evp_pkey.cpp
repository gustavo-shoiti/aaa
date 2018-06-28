#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"
#include "deepfw/cryptography/detail/openssl/errors.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey_type.hpp"

#include "deepfw/core/binary_encoding.hpp"

#include <iostream>

namespace  {

/// função com alta taxa de erro
inline EVP_PKEY * env_pkey_dup(EVP_PKEY * evp_pkey)
{
    if(evp_pkey == nullptr)
        return nullptr;

    EVP_PKEY * evp_pkey_dup = deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_new();

    if(deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_type(evp_pkey->type) == EVP_PKEY_RSA) {

        RSA * rsa = deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_get1_RSA(evp_pkey);
        deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_set1_RSA(evp_pkey_dup, rsa);
        deepfw::cryptography::detail::openssl::get_functions()->RSA_free(rsa);

    } else if(deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_type(evp_pkey->type) == EVP_PKEY_DSA) {

        DSA * dsa = deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_get1_DSA(evp_pkey);
        deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_set1_DSA(evp_pkey_dup, dsa);
        deepfw::cryptography::detail::openssl::get_functions()->DSA_free(dsa);

    } else if(deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_type(evp_pkey->type) == EVP_PKEY_DH) {

        DH * dh = deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_get1_DH(evp_pkey);
        deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_set1_DH(evp_pkey_dup, dh);
        deepfw::cryptography::detail::openssl::get_functions()->DH_free(dh);

    } else if(deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_type(evp_pkey->type) == EVP_PKEY_EC) {

        EC_KEY * ec = deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_get1_EC_KEY(evp_pkey);
        deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_set1_EC_KEY(evp_pkey_dup, ec);
        deepfw::cryptography::detail::openssl::get_functions()->EC_KEY_free(ec);

    } else {
        /* rs = deepfw::cryptography::detail::openssl::get_result_status<deepfw::cryptography::result_status_code::openssl::erro_interno>("env_pkey_dup", "nullptr", "Nao foi possivel identificar o tipo de 'EVP_PKEY'"); */
        /* nao está sendo identificado o erro caso ocorra um erro, pois esta função é chamada dentro de um construtor apenas */
        /* FIXME: unreachable */
    }

    return evp_pkey_dup;
}

void free_evp_pkey(EVP_PKEY *ptr)
{
    /* https://www.openssl.org/docs/man1.1.0/crypto/EVP_PKEY_free.html */
    /* se this->EVP_PKEY_ptr_ for nullptr, nada será feito */
    /* ocorrerá casos em que isto irá acontecer devido ao construtor de move */
    deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_free(ptr);
}

}

deepfw::cryptography::detail::openssl::evp_pkey::evp_pkey(deepfw::cryptography::detail::openssl::evp_pkey &&other) noexcept
{
    this->EVP_PKEY_ptr_ = other.EVP_PKEY_ptr_;
    other.EVP_PKEY_ptr_ = nullptr;
}

deepfw::cryptography::detail::openssl::evp_pkey::evp_pkey(const deepfw::cryptography::detail::openssl::evp_pkey &other)
{
    this->EVP_PKEY_ptr_ = env_pkey_dup(other.EVP_PKEY_ptr_);
}

deepfw::cryptography::detail::openssl::evp_pkey::evp_pkey(EVP_PKEY *&&evp_pkey) noexcept
{
    this->EVP_PKEY_ptr_ = evp_pkey;
    evp_pkey = nullptr;
}

deepfw::cryptography::detail::openssl::evp_pkey::~evp_pkey()
{
    free_evp_pkey(this->EVP_PKEY_ptr_);
}

EVP_PKEY * deepfw::cryptography::detail::openssl::evp_pkey::get() const noexcept
{
    return this->EVP_PKEY_ptr_;
}

deepfw::core::byte_array deepfw::cryptography::detail::openssl::evp_pkey::to_der(deepfw::core::result_status &rs) const
{
    unsigned char *buffer = nullptr;
    unsigned char **x509_buffer = &buffer;

    if(this->EVP_PKEY_ptr_ == nullptr) {
        rs = deepfw::cryptography::detail::openssl::errors::generic;
        rs.set_argument("openssl_invalid_value", "o atributo interno EVP_PKEY_ptr tem o valor nullptr");
        rs.set_argument("deepfw_cryptography_function", "deepfw::cryptography::detail::openssl::evp_pkey::to_der(deepfw::core::result_status &)");
        return {};
    }

    int size = deepfw::cryptography::detail::openssl::get_functions()->i2d_PrivateKey(this->EVP_PKEY_ptr_, x509_buffer);

    if(size == 0) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return {};
    }

    deepfw::core::byte_array byte_array(&x509_buffer[0][0], &x509_buffer[0][size]);

    deepfw::cryptography::detail::openssl::get_functions()->OPENSSL_free(buffer);

    return byte_array;
}

deepfw::core::byte_array deepfw::cryptography::detail::openssl::evp_pkey::to_pem(deepfw::core::result_status &rs) const
{
    deepfw::core::byte_array der = this->to_der(rs);

    if(rs.has_failed())
        return {};

    std::string str = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, der);
    return deepfw::core::byte_array(str.begin(), str.end());
}
