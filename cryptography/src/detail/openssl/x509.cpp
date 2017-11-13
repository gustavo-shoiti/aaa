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

    std::size_t size = bio->num_write + 1;
    char * internal_pem = new char[size];

    if (internal_pem == nullptr) {
        BIO_free(bio);
        return {};
    }

    std::memset(internal_pem, 0, size);
    BIO_read(bio, internal_pem, deepfw::core::adjust_integral<int>(size - 1));

    BIO_free(bio);

    deepfw::core::byte_array pem;

    pem.insert(pem.begin(), &internal_pem[0], &internal_pem[size]);
    delete[] internal_pem;

    return pem;
}

