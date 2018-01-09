#include "deepfw/cryptography/detail/openssl/x509.hpp"

#include "deepfw/core/binary_encoding.hpp"

#include <openssl/pem.h>

deepfw::cryptography::detail::openssl::x509::x509(X509 *&&temp_x509) noexcept
{
    this->x509_ptr_ = temp_x509;
    temp_x509 = nullptr;
}

deepfw::cryptography::detail::openssl::x509::~x509()
{
    X509_free(this->x509_ptr_);
}

deepfw::cryptography::detail::openssl::x509::x509(const deepfw::cryptography::detail::openssl::x509 &other) noexcept
{
    this->x509_ptr_ = X509_dup(other.x509_ptr_);
}

deepfw::cryptography::detail::openssl::x509::x509(deepfw::cryptography::detail::openssl::x509 &&other) noexcept
{
    this->x509_ptr_ = other.x509_ptr_;
    other.x509_ptr_ = nullptr;
}

X509 * deepfw::cryptography::detail::openssl::x509::get() const noexcept
{
    return this->x509_ptr_;
}

deepfw::core::byte_array deepfw::cryptography::detail::openssl::x509::to_der() const
{
    unsigned char * buffer = nullptr;
    unsigned char ** x509_buffer = &buffer;

    int size = i2d_X509(this->x509_ptr_, x509_buffer);

    deepfw::core::byte_array byte_array(&x509_buffer[0][0], &x509_buffer[0][size]);
    OPENSSL_free(buffer);

    return byte_array;
}

deepfw::core::byte_array deepfw::cryptography::detail::openssl::x509::to_pem() const
{

    if(this->x509_ptr_ == nullptr)
        return {};

    BIO * bio = BIO_new(BIO_s_mem());

    if (bio == nullptr)
        return {};

    if(0 == PEM_write_bio_X509(bio, this->x509_ptr_)) {
        BIO_free(bio);
        return {};
    }

    deepfw::core::byte_array pem;

    pem.assign(BIO_number_written(bio), 0);

    const int bytes_written = BIO_read(bio, pem.data(), deepfw::core::adjust_integral<int>(pem.size()));

    BIO_free(bio);

    if(bytes_written < 1)
        return {};

    pem.resize(deepfw::core::adjust_integral<std::size_t>(bytes_written));

    return pem;
}
