#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"

#include "deepfw/core/binary_encoding.hpp"

namespace  {

/// função com alta taxa de erro
inline EVP_PKEY * env_pkey_dup(EVP_PKEY * evp_pkey)
{
    EVP_PKEY * evp_pkey_dup = deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_new();

    if(evp_pkey == nullptr)
        return nullptr;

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
    deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_free(this->EVP_PKEY_ptr_);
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

    int size = deepfw::cryptography::detail::openssl::get_functions()->i2d_PrivateKey(this->EVP_PKEY_ptr_, x509_buffer);

    if(size == 0) {
        status.set_argument("", "");
        return {};
    }

    deepfw::core::byte_array byte_array(&x509_buffer[0][0], &x509_buffer[0][size]);

    deepfw::cryptography::detail::openssl::get_functions()->OPENSSL_free(buffer);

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
