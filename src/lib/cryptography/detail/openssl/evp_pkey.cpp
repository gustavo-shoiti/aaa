#include "deep/cryptography/detail/openssl/evp_pkey.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey_type.hpp"

#include "deep/core/binary_encoding.hpp"
#include "deep/core/scope_guard.hpp"

namespace  {

/// função com alta taxa de erro
inline EVP_PKEY * env_pkey_dup(EVP_PKEY * evp_pkey)
{
    if(evp_pkey == nullptr)
        return nullptr;

#if OPENSSL_VERSION_NUMBER >= 0x30000000L
    EVP_PKEY * evp_pkey_dup = deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_dup(evp_pkey);
    if(evp_pkey_dup == nullptr) {
        /* nao está sendo identificado o erro caso ocorra um erro, pois esta função é chamada dentro de um construtor apenas */
        deep::core::show_message_and_exit("Ocorreu uma falha ao duplicar uma 'EVP_PKEY'", 1);
    }
#else
    EVP_PKEY * evp_pkey_dup = deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_new();

    if(deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_base_id(evp_pkey) == EVP_PKEY_RSA) {

        RSA * rsa = deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_get1_RSA(evp_pkey);
        deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_set1_RSA(evp_pkey_dup, rsa);
        deep::cryptography::detail::openssl::get_functions()->RSA_free(rsa);

    } else if(deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_base_id(evp_pkey) == EVP_PKEY_DSA) {

        DSA * dsa = deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_get1_DSA(evp_pkey);
        deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_set1_DSA(evp_pkey_dup, dsa);
        deep::cryptography::detail::openssl::get_functions()->DSA_free(dsa);

    } else if(deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_base_id(evp_pkey) == EVP_PKEY_DH) {

        DH * dh = deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_get1_DH(evp_pkey);
        deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_set1_DH(evp_pkey_dup, dh);
        deep::cryptography::detail::openssl::get_functions()->DH_free(dh);

    } else if(deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_base_id(evp_pkey) == EVP_PKEY_EC) {

        EC_KEY * ec = deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_get1_EC_KEY(evp_pkey);
        deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_set1_EC_KEY(evp_pkey_dup, ec);
        deep::cryptography::detail::openssl::get_functions()->EC_KEY_free(ec);

    } else {
        /* nao está sendo identificado o erro caso ocorra um erro, pois esta função é chamada dentro de um construtor apenas */
        deep::core::show_message_and_exit("Nao foi possivel identificar o tipo de 'EVP_PKEY'", 1);
    }
#endif

    return evp_pkey_dup;
}

void free_evp_pkey(EVP_PKEY *ptr)
{
    /* https://www.openssl.org/docs/man1.1.0/crypto/EVP_PKEY_free.html */
    /* se this->EVP_PKEY_ptr_ for nullptr, nada será feito */
    /* ocorrerá casos em que isto irá acontecer devido ao construtor de move */
    deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_free(ptr);
}

}

deep::cryptography::detail::openssl::evp_pkey::evp_pkey()
{
}

deep::cryptography::detail::openssl::evp_pkey::evp_pkey(EVP_PKEY *&&evp_pkey) noexcept
{
    this->EVP_PKEY_ptr_ = evp_pkey;
    evp_pkey = nullptr;
}

deep::cryptography::detail::openssl::evp_pkey::~evp_pkey()
{
    free_evp_pkey(this->EVP_PKEY_ptr_);
}

deep::cryptography::detail::openssl::evp_pkey::evp_pkey(const deep::cryptography::detail::openssl::evp_pkey &other)
{
    this->EVP_PKEY_ptr_ = env_pkey_dup(other.EVP_PKEY_ptr_);
}

deep::cryptography::detail::openssl::evp_pkey::evp_pkey(deep::cryptography::detail::openssl::evp_pkey &&other) noexcept
{
    this->EVP_PKEY_ptr_ = other.EVP_PKEY_ptr_;
    other.EVP_PKEY_ptr_ = nullptr;
}

deep::cryptography::detail::openssl::evp_pkey& deep::cryptography::detail::openssl::evp_pkey::operator=(const evp_pkey &other)
{
    free_evp_pkey(this->EVP_PKEY_ptr_);
    this->EVP_PKEY_ptr_ = env_pkey_dup(other.EVP_PKEY_ptr_);
    return * this;
}

deep::cryptography::detail::openssl::evp_pkey& deep::cryptography::detail::openssl::evp_pkey::operator=(evp_pkey &&other) noexcept
{
    free_evp_pkey(this->EVP_PKEY_ptr_);
    this->EVP_PKEY_ptr_ = std::move(other.EVP_PKEY_ptr_);
    other.EVP_PKEY_ptr_ = nullptr;
    return * this;
}

deep::cryptography::detail::openssl::evp_pkey deep::cryptography::detail::openssl::evp_pkey::from_der(const deep::core::byte_array &der,
                                                                                                      deep::cryptography::evp_private_key::type type,
                                                                                                      deep::core::result::stack &rs)
{
    EVP_PKEY * pkey = nullptr;

    if(rs.has_failed())
        return {};

    const unsigned char * buffer = der.data();
    const unsigned char ** key_buffer = &buffer;

    deep::cryptography::detail::openssl::get_functions()->d2i_PrivateKey(deep::cryptography::detail::openssl::to_type(type), &pkey, key_buffer, deep::core::adjust_integral<long int>(der.size()));

    return deep::cryptography::detail::openssl::evp_pkey{std::move(pkey)};
}

deep::cryptography::detail::openssl::evp_pkey deep::cryptography::detail::openssl::evp_pkey::from_evp_private_key(const deep::cryptography::evp_private_key &evp_private_key, deep::core::result::stack &rs)
{
    deep::core::byte_array der = evp_private_key.to_byte_array(deep::cryptography::encoding::der, rs);
    if(rs.has_failed())
        return {};

    return deep::cryptography::detail::openssl::evp_pkey::from_der(der, evp_private_key.get_type(), rs);
}

EVP_PKEY * deep::cryptography::detail::openssl::evp_pkey::get() const noexcept
{
    return this->EVP_PKEY_ptr_;
}

deep::core::byte_array deep::cryptography::detail::openssl::evp_pkey::to_der(deep::core::result::stack &rs) const
{
    unsigned char *buffer = nullptr;
    unsigned char **x509_buffer = &buffer;

    if(this->EVP_PKEY_ptr_ == nullptr) {
        rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                      {"openssl_invalid_value", "o atributo interno EVP_PKEY_ptr tem o valor nullptr"},
                      {"deepbase_cryptography_function", "deep::cryptography::detail::openssl::evp_pkey::to_der(deep::core::result::stack &)"}
                  });

        return {};
    }

    int size = deep::cryptography::detail::openssl::get_functions()->i2d_PrivateKey(this->EVP_PKEY_ptr_, x509_buffer);

    if(size == 0) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::core::byte_array byte_array(&x509_buffer[0][0], &x509_buffer[0][size]);

    deep::cryptography::detail::openssl::get_functions()->OPENSSL_free(buffer);

    return byte_array;
}

deep::core::byte_array deep::cryptography::detail::openssl::evp_pkey::to_pem(deep::core::result::stack &rs) const
{
    if(this->EVP_PKEY_ptr_ == nullptr)
        return {};

    BIO * bio = deep::cryptography::detail::openssl::get_functions()->BIO_new(deep::cryptography::detail::openssl::get_functions()->BIO_s_mem());

    if(bio == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    auto bio_sg = deep::core::make_scope_guard([&bio]() { deep::cryptography::detail::openssl::get_functions()->BIO_free(bio); });

    if(!deep::cryptography::detail::openssl::get_functions()->PEM_write_bio_PrivateKey(bio, this->EVP_PKEY_ptr_, nullptr, nullptr, 0, nullptr, nullptr)) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::core::byte_array pem;

    pem.assign(deep::cryptography::detail::openssl::get_functions()->BIO_number_written(bio), 0);

    const int bytes_written = deep::cryptography::detail::openssl::get_functions()->BIO_read(bio, pem.data(), deep::core::adjust_integral<int>(pem.size()));

    if(bytes_written < 1) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    pem.resize(deep::core::adjust_integral<std::size_t>(bytes_written));

    return pem;
}
