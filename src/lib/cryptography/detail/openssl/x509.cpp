#include "deep/cryptography/detail/openssl/x509.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"

#include "deep/core/binary_encoding.hpp"

deep::cryptography::detail::openssl::x509::x509(X509 *&&temp_x509) noexcept
{
    this->x509_ptr_ = temp_x509;
    temp_x509 = nullptr;
}

deep::cryptography::detail::openssl::x509::~x509()
{
    if(this->x509_ptr_ != nullptr)
        deep::cryptography::detail::openssl::get_functions()->X509_free(this->x509_ptr_);
}

deep::cryptography::detail::openssl::x509::x509(deep::cryptography::detail::openssl::x509 &&other) noexcept
{
    this->x509_ptr_ = other.x509_ptr_;
    other.x509_ptr_ = nullptr;
}

deep::cryptography::detail::openssl::x509::x509(const deep::cryptography::detail::openssl::x509 &other) noexcept
{
    if(other.x509_ptr_ != nullptr)
        this->x509_ptr_ = deep::cryptography::detail::openssl::get_functions()->X509_dup(other.x509_ptr_);
    else
        this->x509_ptr_ = nullptr;
}

deep::cryptography::detail::openssl::x509& deep::cryptography::detail::openssl::x509::operator=(deep::cryptography::detail::openssl::x509 &&other) noexcept
{
    this->x509_ptr_ = other.x509_ptr_;
    other.x509_ptr_ = nullptr;
    return *this;
}

deep::cryptography::detail::openssl::x509& deep::cryptography::detail::openssl::x509::operator=(const deep::cryptography::detail::openssl::x509 &other) noexcept
{
    if(other.x509_ptr_ != nullptr) {
        this->x509_ptr_ = deep::cryptography::detail::openssl::get_functions()->X509_dup(other.x509_ptr_);

    } else if(this->x509_ptr_ != nullptr) {
        deep::cryptography::detail::openssl::get_functions()->X509_free(this->x509_ptr_);
        this->x509_ptr_ = nullptr;
    }

    return *this;
}

deep::core::byte_array deep::cryptography::detail::openssl::x509::to_der(deep::core::result::stack &rs) const
{
    unsigned char * buffer = nullptr;
    unsigned char ** x509_buffer = &buffer;

    if(this->x509_ptr_ == nullptr) {
        rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                      {"openssl_invalid_value", "o atributo interno x509_ptr_ tem o valor nullptr"},
                      {"deepbase_cryptography_function", "deep::cryptography::detail::openssl::x509::to_der(deep::core::result::stack &)"}
                  });

        return {};
    }

    int size = deep::cryptography::detail::openssl::get_functions()->i2d_X509(this->x509_ptr_, x509_buffer);

    if(size == 0) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::core::byte_array der(&x509_buffer[0][0], &x509_buffer[0][size]);
    deep::cryptography::detail::openssl::get_functions()->OPENSSL_free(buffer);

    return der;
}

deep::core::byte_array deep::cryptography::detail::openssl::x509::to_pem(deep::core::result::stack &rs) const
{
    if(this->x509_ptr_ == nullptr){
        rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                {"openssl_invalid_value", "o atributo interno x509_ptr_ tem o valor nullptr"},
                {"deepbase_cryptography_function", "deep::cryptography::detail::openssl::x509::to_pem(deep::core::result::stack &)"}
        });

        return {};
    }

    BIO * bio = deep::cryptography::detail::openssl::get_functions()->BIO_new(deep::cryptography::detail::openssl::get_functions()->BIO_s_mem());

    if(bio == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    if(0 == deep::cryptography::detail::openssl::get_functions()->PEM_write_bio_X509(bio, this->x509_ptr_)) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        deep::cryptography::detail::openssl::get_functions()->BIO_free(bio);
        return {};
    }

    deep::core::byte_array pem;

    pem.assign(deep::cryptography::detail::openssl::get_functions()->BIO_number_written(bio), 0);

    const int bytes_written = deep::cryptography::detail::openssl::get_functions()->BIO_read(bio, pem.data(), deep::core::adjust_integral<int>(pem.size()));

    deep::cryptography::detail::openssl::get_functions()->BIO_free(bio);

    if(bytes_written < 1) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    pem.resize(deep::core::adjust_integral<std::size_t>(bytes_written));

    return pem;
}

const ASN1_TIME * deep::cryptography::detail::openssl::x509::get_not_after() const
{
    if(this->x509_ptr_ == nullptr)
        return nullptr;

    /* https://www.openssl.org/docs/man1.1.0/crypto/X509_CRL_set1_lastUpdate.html
     * X509_get_notBefore() and X509_get_notAfter() were deprecated in OpenSSL 1.1.0
    */
    return X509_get_notAfter(this->x509_ptr_);
}

const ASN1_TIME * deep::cryptography::detail::openssl::x509::get_not_before() const
{
    if(this->x509_ptr_ == nullptr)
        return nullptr;

    /* https://www.openssl.org/docs/man1.1.0/crypto/X509_CRL_set1_lastUpdate.html
     * X509_get_notBefore() and X509_get_notAfter() were deprecated in OpenSSL 1.1.0
    */
    return X509_get_notBefore(this->x509_ptr_);
}
