#include "deepfw/cryptography/detail/openssl/x509.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"
#include "deepfw/cryptography/detail/openssl/errors.hpp"

#include "deepfw/core/binary_encoding.hpp"

deepfw::cryptography::detail::openssl::x509::x509(X509 *&&temp_x509) noexcept
{
    this->x509_ptr_ = temp_x509;
    temp_x509 = nullptr;
}

deepfw::cryptography::detail::openssl::x509::~x509()
{
    if(this->x509_ptr_ != nullptr)
        deepfw::cryptography::detail::openssl::get_functions()->X509_free(this->x509_ptr_);
}

deepfw::cryptography::detail::openssl::x509::x509(const deepfw::cryptography::detail::openssl::x509 &other) noexcept
{
    if(other.x509_ptr_ != nullptr)
        this->x509_ptr_ = deepfw::cryptography::detail::openssl::get_functions()->X509_dup(other.x509_ptr_);
    else
        this->x509_ptr_ = nullptr;
}

deepfw::cryptography::detail::openssl::x509::x509(deepfw::cryptography::detail::openssl::x509 &&other) noexcept
{
    this->x509_ptr_ = other.x509_ptr_;
    other.x509_ptr_ = nullptr;
}

deepfw::core::byte_array deepfw::cryptography::detail::openssl::x509::to_der(deepfw::core::result_status &rs) const
{
    unsigned char * buffer = nullptr;
    unsigned char ** x509_buffer = &buffer;

    if(this->x509_ptr_ == nullptr) {
        rs = deepfw::cryptography::detail::openssl::errors::generic;
        rs.set_argument("openssl_invalid_value", "o atributo interno EVP_PKEY_ptr tem o valor nullptr");
        rs.set_argument("deepfw_cryptography_function", "deepfw::cryptography::detail::openssl::x509::to_der(deepfw::core::result_status &)");
        return {};
    }

    int size = deepfw::cryptography::detail::openssl::get_functions()->i2d_X509(this->x509_ptr_, x509_buffer);

    if(size == 0) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return {};
    }

    deepfw::core::byte_array der(&x509_buffer[0][0], &x509_buffer[0][size]);
    deepfw::cryptography::detail::openssl::get_functions()->OPENSSL_free(buffer);

    return der;
}

deepfw::core::byte_array deepfw::cryptography::detail::openssl::x509::to_pem(deepfw::core::result_status &rs) const
{
    if(this->x509_ptr_ == nullptr)
        return {};

    BIO * bio = deepfw::cryptography::detail::openssl::get_functions()->BIO_new(deepfw::cryptography::detail::openssl::get_functions()->BIO_s_mem());

    if(bio == nullptr) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return {};
    }

    if(0 == deepfw::cryptography::detail::openssl::get_functions()->PEM_write_bio_X509(bio, this->x509_ptr_)) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        deepfw::cryptography::detail::openssl::get_functions()->BIO_free(bio);
        return {};
    }

    deepfw::core::byte_array pem;

    pem.assign(deepfw::cryptography::detail::openssl::get_functions()->BIO_number_written(bio), 0);

    const int bytes_written = deepfw::cryptography::detail::openssl::get_functions()->BIO_read(bio, pem.data(), deepfw::core::adjust_integral<int>(pem.size()));

    deepfw::cryptography::detail::openssl::get_functions()->BIO_free(bio);

    if(bytes_written < 1) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return {};
    }

    pem.resize(deepfw::core::adjust_integral<std::size_t>(bytes_written));

    return pem;
}

ASN1_TIME * deepfw::cryptography::detail::openssl::x509::get_not_after()
{
    if(this->x509_ptr_ == nullptr)
        return nullptr;

    /* https://www.openssl.org/docs/man1.1.0/crypto/X509_CRL_set1_lastUpdate.html
     * X509_get_notBefore() and X509_get_notAfter() were deprecated in OpenSSL 1.1.0
    */
    return X509_get_notAfter(this->x509_ptr_);
}

ASN1_TIME * deepfw::cryptography::detail::openssl::x509::get_not_before()
{
    if(this->x509_ptr_ == nullptr)
        return nullptr;

    /* https://www.openssl.org/docs/man1.1.0/crypto/X509_CRL_set1_lastUpdate.html
     * X509_get_notBefore() and X509_get_notAfter() were deprecated in OpenSSL 1.1.0
    */
    return X509_get_notBefore(this->x509_ptr_);
}
