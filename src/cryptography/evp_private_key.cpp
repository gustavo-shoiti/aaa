#include "deepfw/cryptography/evp_private_key.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"

#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/binary_encoding.hpp"

#include <iostream>

namespace  {

/*inline EVP_PKEY * construct(PKCS12 * p12, const std::string &password)
{
    X509 *x509;
    EVP_PKEY *pkey;

    if(!p12) {
        std::cout << "error on reading" << std::endl;
        ERR_print_errors_fp(stderr);
        return NULL;
    }

    if(!PKCS12_parse(p12, password.data(), &pkey, &x509, NULL)) {
        std::cout << "error on parsing" << std::endl;
        ERR_print_errors_fp(stderr);
        return NULL;
    }

    X509_free(x509);

    return pkey;
}

inline int to_type(deepfw::cryptography::evp_private_key::type type)
{
    switch(type) {
        case deepfw::cryptography::evp_private_key::type::rsa: return EVP_PKEY_RSA;
        case deepfw::cryptography::evp_private_key::type::dsa: return EVP_PKEY_DSA;
        case deepfw::cryptography::evp_private_key::type::dh:  return EVP_PKEY_DH;
        case deepfw::cryptography::evp_private_key::type::ec:  return EVP_PKEY_EC;
    }

    return 0;
}

inline deepfw::core::optional<deepfw::cryptography::evp_private_key::type> to_type(int type)
{
    switch(type) {
        case EVP_PKEY_RSA: return deepfw::cryptography::evp_private_key::type::rsa;
        case EVP_PKEY_DSA: return deepfw::cryptography::evp_private_key::type::dsa;
        case EVP_PKEY_DH:  return deepfw::cryptography::evp_private_key::type::dh;
        case EVP_PKEY_EC:  return deepfw::cryptography::evp_private_key::type::ec;
    }

    return deepfw::core::nullopt;
}*/

inline EVP_PKEY * evp_pkey_from_der(const deepfw::core::byte_array &byte_array, deepfw::cryptography::evp_private_key::type type)
{
    EVP_PKEY * evp_pkey = nullptr;
    const unsigned char * buffer = byte_array.data();
    const unsigned char **  evp_pkey_buffer = &buffer;
    deepfw::cryptography::detail::openssl::get_functions()->d2i_PrivateKey(deepfw::cryptography::detail::openssl::to_type(type),
                                                                           &evp_pkey,
                                                                           evp_pkey_buffer,
                                                                           deepfw::core::adjust_integral<long int>(byte_array.size()));

    return evp_pkey;
}

inline EVP_PKEY * evp_pkey_from_pem(const deepfw::core::byte_array &byte_array)
{
    BIO * bio = nullptr;

    if(deepfw::cryptography::detail::openssl::get_functions()->BIO_write(bio, byte_array.data(), deepfw::core::adjust_integral<int>(byte_array.size())) > 0) {

        EVP_PKEY * evp_pkey = nullptr;
        evp_pkey = deepfw::cryptography::detail::openssl::get_functions()->PEM_read_bio_PrivateKey(bio, &evp_pkey, nullptr, nullptr);

        deepfw::cryptography::detail::openssl::get_functions()->BIO_free(bio);

        return evp_pkey;
    }

    return nullptr;
}

}

DEEPFW_DEFINE_PIMPL(deepfw::cryptography::evp_private_key, deepfw::cryptography::detail::openssl::evp_pkey)

deepfw::core::optional<deepfw::cryptography::evp_private_key> deepfw::cryptography::load_evp_private_key(deepfw::cryptography::encoding encoding, const deepfw::core::byte_array &bytes_certificate, deepfw::cryptography::evp_private_key::type type, deepfw::core::result_status &status)
{
    /*BIO * bio;

    if( (bio = BIO_new_mem_buf(bytes_certificate.data(), deepfw::core::adjust_integral<int>(bytes_certificate.size()))) ) {
        PKCS12 *p12;
        if( (p12 = d2i_PKCS12_bio(bio, NULL)) ) {
            EVP_PKEY * pkey = construct(p12, password);
            this->type_private_key_ = pkey->type;

            unsigned char *buffer = nullptr;
            unsigned char **x509_buffer = &buffer;

            int size = i2d_PrivateKey(pkey, x509_buffer);

            //for(int x = 0; x < size; x++) {
                //this->der_.push_back(x509_buffer[0][x]);

            this->der_.insert(this->der_.begin(), &x509_buffer[0][0], &x509_buffer[0][size]);

            PKCS12_free(p12);
            EVP_PKEY_free(pkey);
            OPENSSL_free(buffer);

        } else {
            //error = make_error_condition(deepfw::cryptography::detail::autenticate_errors::DecodePKCS12Error);
            status.set_argument("", "");
            return {};
        }

        BIO_free(bio);
    } else {
        //error = make_error_condition(deepfw::cryptography::detail::autenticate_errors::AllocationBioError);
        status.set_argument("", "");
        return {};
    }*/

    EVP_PKEY * evp_pkey = nullptr;

    switch(encoding) {
    case deepfw::cryptography::encoding::der: evp_pkey = evp_pkey_from_der(bytes_certificate, type); break;
    case deepfw::cryptography::encoding::pem: evp_pkey = evp_pkey_from_pem(bytes_certificate); break;
    }

    if(evp_pkey == nullptr) {
        status.set_severity(deepfw::core::result_severity::error);
        status.set_argument("evp_pkey", "nao foi possivel transformar byte_array para um evp_pkey");
        return deepfw::core::nullopt;
    }

    deepfw::cryptography::evp_private_key evp_private_key;
    deepfw::core::pimpl::construct_data(&evp_private_key, std::move(evp_pkey));

    return evp_private_key;
}

deepfw::core::optional<deepfw::core::byte_array> deepfw::cryptography::save_evp_private_key(deepfw::cryptography::encoding encoding, const deepfw::cryptography::evp_private_key &evp_private_key, deepfw::core::result_status &status)
{
    switch(encoding) {
    case deepfw::cryptography::encoding::der: return deepfw::core::pimpl::get_data(&evp_private_key).to_der(status);
    case deepfw::cryptography::encoding::pem: return deepfw::core::pimpl::get_data(&evp_private_key).to_pem(status);
    }

    return deepfw::core::nullopt;
}

deepfw::cryptography::evp_private_key::evp_private_key()
{
}

deepfw::cryptography::evp_private_key::evp_private_key(const deepfw::cryptography::evp_private_key &other)
{
    DEEPFW_D(&other);

    /* construi com o construtor de copia de deepfw::cryptography::detail::openssl::evp_pkey */
    deepfw::core::pimpl::construct_data(this, d);
}

deepfw::cryptography::evp_private_key::evp_private_key(deepfw::cryptography::evp_private_key &&other)
{
    DEEPFW_D(&other);
    deepfw::core::pimpl::construct_data(this, std::move(d));
}

deepfw::cryptography::evp_private_key::~evp_private_key()
{
    deepfw::core::pimpl::destruct_data(this);
}

deepfw::core::optional<deepfw::cryptography::evp_private_key::type> deepfw::cryptography::evp_private_key::get_type() const
{
    DEEPFW_D(this);

    switch(d.get()->type) {
    case EVP_PKEY_RSA: return deepfw::cryptography::evp_private_key::type::rsa;
    case EVP_PKEY_DSA: return deepfw::cryptography::evp_private_key::type::dsa;
    case EVP_PKEY_DH:  return deepfw::cryptography::evp_private_key::type::dh;
    case EVP_PKEY_EC:  return deepfw::cryptography::evp_private_key::type::ec;
    }

    return deepfw::core::nullopt;
}
