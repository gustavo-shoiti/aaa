#ifndef DEEP_LAUNCHER_OPENSSL_FUNCTIONS_HPP_INCLUDED
#define DEEP_LAUNCHER_OPENSSL_FUNCTIONS_HPP_INCLUDED

#include "deep/launcher/openssl/config.h"

#include "deep/core/pimpl.hpp"

#include <openssl/evp.h>
#include <openssl/x509.h>
#include <openssl/x509v3.h>
#include <openssl/pem.h>
#include <openssl/pkcs12.h>
#include <openssl/err.h>
#include <openssl/ssl.h>
#include <openssl/evp.h>

#include <type_traits>
#include <functional>
#include <tuple>
#include <string>

namespace deep {
namespace launcher {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace openssl {
namespace detail {

template <typename From, typename To> struct all_is_convertible;
template <bool IsFunction, typename, typename...> struct c_function_arguments_match_impl;

template <typename... From>
struct all_is_convertible<std::tuple<From...>, std::tuple<>> : std::false_type {};

template <typename... To>
struct all_is_convertible<std::tuple<>, std::tuple<To...>> : std::false_type {};

template <typename From, typename To>
struct all_is_convertible<std::tuple<From>, std::tuple<To>> : std::is_convertible<From, To> {};

template <>
struct all_is_convertible<std::tuple<>, std::tuple<>> : std::true_type {};

template <typename From1, typename To1, typename... FromN, typename... ToN>
struct all_is_convertible<std::tuple<From1, FromN...>, std::tuple<To1, ToN...>>
        : std::integral_constant<bool, std::is_convertible<From1, To1>::value &&
                                       all_is_convertible<std::tuple<FromN...>, std::tuple<ToN...>>::value>
{
};

template <typename T, typename... U>
struct c_function_arguments_match_impl<false, T, U...> : std::false_type {};

template <typename R, typename... RArgs, typename... Args>
struct c_function_arguments_match_impl<true, R(RArgs...), Args...> : all_is_convertible<std::tuple<Args...>, std::tuple<RArgs...>> {};

template <typename F, typename... Args>
struct c_function_arguments_match : c_function_arguments_match_impl<std::is_function<F>::value, F, Args...> {};

struct functions_data;

} /* detail */

#define DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION_TYPE( _m_Name, _m_Type ) \
    template <typename... Args> \
    DEEPBASE_LAUNCHEROPENSSL_VISIBILITY_METHODTEMPLATE \
    std::enable_if_t< \
        deep::launcher::openssl::detail::c_function_arguments_match<_m_Type, Args&&...>::value, \
        std::function<_m_Type>::result_type \
    > _m_Name(Args &&... a) const noexcept(noexcept(::_m_Name(std::forward<Args>(a)...))) { \
        return reinterpret_cast<std::add_pointer_t<_m_Type>>(this->get_function_pointer(#_m_Name))(std::forward<Args>(a)...); \
    }

#define DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION( _m_Name ) DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION_TYPE( _m_Name, decltype(::_m_Name) )

class DEEPBASE_LAUNCHEROPENSSL_VISIBILITY_CLASS functions
{
public:
    functions();
    functions(const functions &) = delete;
    ~functions();

    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(BIO_free)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(BIO_new)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(BIO_new_mem_buf)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(BIO_number_written)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(BIO_read)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(BIO_s_mem)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(BIO_write)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(CRYPTO_free)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(ERR_error_string)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(ERR_get_error)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_128_cbc)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_128_ofb)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_128_ctr)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_128_ccm)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_128_gcm)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_128_cfb1)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_128_cfb8)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_128_cfb128)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_192_cbc)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_192_ofb)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_192_ctr)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_192_ccm)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_192_gcm)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_192_cfb1)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_192_cfb8)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_192_cfb128)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_256_cbc)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_256_ofb)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_256_ctr)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_256_ccm)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_256_gcm)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_256_cfb1)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_256_cfb8)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_aes_256_cfb128)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CipherInit)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CipherUpdate)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CipherFinal)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CIPHER_CTX_free) // Não estão na documentação da OpenSSL 1.0.2 mas estão no fonte e existem
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CIPHER_CTX_new)  // Não estão na documentação da OpenSSL 1.0.2 mas estão no fonte e existem
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_DigestFinal_ex)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_DigestInit_ex)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_DigestUpdate)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_MD_CTX_copy_ex)

#if OPENSSL_VERSION_NUMBER >= 0x30000000L
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CIPHER_get_key_length)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CIPHER_get_iv_length)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CIPHER_CTX_get_block_size)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_DigestSignUpdate)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_dup)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(ERR_get_error_all)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_get_base_id)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_get_size)
#else
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CIPHER_key_length)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CIPHER_iv_length)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_CIPHER_CTX_block_size)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(DH_free)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(DSA_free)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EC_KEY_free)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(ERR_get_error_line_data)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_get1_DH)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_get1_DSA)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_get1_EC_KEY)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_get1_RSA)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_set1_DH)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_set1_DSA)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_set1_EC_KEY)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_set1_RSA)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(RSA_free)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_size)
#endif

#if OPENSSL_VERSION_NUMBER >= 0x10100000L && OPENSSL_VERSION_NUMBER < 0x30000000L
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_base_id)
#endif

#if OPENSSL_VERSION_NUMBER >= 0x10100000L
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_MD_CTX_new)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_MD_CTX_free)
#else
    ::EVP_MD_CTX *EVP_MD_CTX_new() const {
        return reinterpret_cast<std::add_pointer_t<decltype(::EVP_MD_CTX_create)>>(this->get_function_pointer("EVP_MD_CTX_create"))();
    }

    void EVP_MD_CTX_free(::EVP_MD_CTX *ctx) const {
        reinterpret_cast<std::add_pointer_t<decltype(::EVP_MD_CTX_destroy)>>(this->get_function_pointer("EVP_MD_CTX_destroy"))(ctx);
    }

    int EVP_PKEY_base_id(const ::EVP_PKEY *pkey) const {
        return this->EVP_PKEY_type(pkey->type);
    }
#endif

#if OPENSSL_VERSION_NUMBER >= 0x10101000L
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_new_raw_private_key)
#else
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_new_mac_key)
#endif
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_free)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_new)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_PKEY_type)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_sha1)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_sha224)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_sha256)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_sha384)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_sha512)
    // OPENSSL_free -- é uma macro para CRYPTO_free
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(PEM_read_bio_PrivateKey)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(PEM_write_bio_PrivateKey)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(PEM_read_bio_X509)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(PEM_write_bio_X509)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(PKCS12_free)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(PKCS12_parse)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(SSL_CTX_use_PrivateKey)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(SSL_CTX_use_certificate)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(X509_dup)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(X509_free)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(d2i_PKCS12_bio)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(d2i_PrivateKey)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(d2i_X509)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(i2d_PrivateKey)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(i2d_X509)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(ERR_error_string_n)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_DigestSignInit)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_DigestSignFinal)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(EVP_MD_CTX_copy)

    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(X509_get_ext_by_NID)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(X509_get_ext_d2i)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(GENERAL_NAME_get0_otherName)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(OBJ_obj2txt)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(ASN1_TYPE_get_octetstring)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(ASN1_STRING_to_UTF8)

    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(X509_get_subject_name)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(X509_NAME_entry_count)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(X509_NAME_get_entry)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(X509_NAME_ENTRY_get_object)
    DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION(X509_NAME_ENTRY_get_data)

    functions &operator=(const functions &) = delete;

private:
    friend deep::launcher::openssl::detail::functions_data;

    /* Esse métodos estão declarados aqui mas não são implementados de propósito */
    functions(functions &&) noexcept;
    functions &operator=(functions &&) noexcept;
    /* */

    void *get_function_pointer(const std::string &name) const noexcept;

    deep::core::pimpl::container<deep::launcher::openssl::detail::functions_data> impl_;
};

#undef DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION
#undef DEEP_LAUNCHER_DECLARE_3RDPARTY_FUNCTION_TYPE

} /* openssl */
DEEPBASE_VERSIONNAMESPACE_END
} /* launcher */
} /* deep */

#endif /*  DEEP_LAUNCHER_OPENSSL_FUNCTIONS_HPP_INCLUDED */
