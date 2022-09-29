#include "deep/cryptography/detail/openssl/evp_cipher_ctx.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"

namespace {

void destroy_evp_cipher_ctx(EVP_CIPHER_CTX *&ptr)
{
    if(ptr != nullptr) {
        deep::cryptography::detail::openssl::get_functions()->EVP_CIPHER_CTX_free(ptr);
        ptr = nullptr;
    }
}

}

deep::cryptography::detail::openssl::evp_cipher_ctx::evp_cipher_ctx(EVP_CIPHER_CTX *&&evp_cipher_ctx) noexcept
{
    this->EVP_CIPHER_CTX_ptr_ = evp_cipher_ctx;
    evp_cipher_ctx = nullptr;
}

deep::cryptography::detail::openssl::evp_cipher_ctx::evp_cipher_ctx(deep::cryptography::detail::openssl::evp_cipher_ctx &&other) noexcept
{
    this->EVP_CIPHER_CTX_ptr_ = other.EVP_CIPHER_CTX_ptr_;
    other.EVP_CIPHER_CTX_ptr_ = nullptr;
}

deep::cryptography::detail::openssl::evp_cipher_ctx::~evp_cipher_ctx()
{
    destroy_evp_cipher_ctx(this->EVP_CIPHER_CTX_ptr_);
}

EVP_CIPHER_CTX* deep::cryptography::detail::openssl::evp_cipher_ctx::get() const noexcept
{
    return this->EVP_CIPHER_CTX_ptr_;
}

deep::cryptography::detail::openssl::evp_cipher_ctx& deep::cryptography::detail::openssl::evp_cipher_ctx::operator=(deep::cryptography::detail::openssl::evp_cipher_ctx &&other) noexcept
{
    destroy_evp_cipher_ctx(this->EVP_CIPHER_CTX_ptr_);
    this->EVP_CIPHER_CTX_ptr_ = other.EVP_CIPHER_CTX_ptr_;
    other.EVP_CIPHER_CTX_ptr_ = nullptr;
    return *this;
}
