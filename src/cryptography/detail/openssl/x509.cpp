#include "deepfw/cryptography/detail/openssl/x509.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"

#include "deepfw/core/binary_encoding.hpp"

deepfw::cryptography::detail::openssl::x509::x509(X509 *&&temp_x509) noexcept
{
    this->x509_ptr_ = temp_x509;
    temp_x509 = nullptr;
}

deepfw::cryptography::detail::openssl::x509::~x509()
{
    deepfw::cryptography::detail::openssl::get_functions()->X509_free(this->x509_ptr_);
}

deepfw::cryptography::detail::openssl::x509::x509(const deepfw::cryptography::detail::openssl::x509 &other) noexcept
{
    this->x509_ptr_ = deepfw::cryptography::detail::openssl::get_functions()->X509_dup(other.x509_ptr_);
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

deepfw::core::byte_array deepfw::cryptography::detail::openssl::x509::to_der(deepfw::core::result_status &rs) const
{
    unsigned char * buffer = nullptr;
    unsigned char ** x509_buffer = &buffer;

    int size = deepfw::cryptography::detail::openssl::get_functions()->i2d_X509(this->x509_ptr_, x509_buffer);

    if(size == 0) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return {};
    }

    deepfw::core::byte_array byte_array(&x509_buffer[0][0], &x509_buffer[0][size]);
    deepfw::cryptography::detail::openssl::get_functions()->OPENSSL_free(buffer);

    return byte_array;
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
