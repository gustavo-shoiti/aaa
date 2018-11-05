#include "deep/cryptography/detail/openssl/evp_md_ctx.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"

#include "deep/core/show_message_and_exit.hpp"

namespace {

EVP_MD_CTX * evp_md_ctx_dup(const EVP_MD_CTX * evp_md_ctx)
{
    EVP_MD_CTX * temp = deep::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_create();

    if(temp == nullptr)
        deep::core::show_message_and_exit("Falha ao duplicar um 'EVP_MD_CTX'", 1);

    deep::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_copy(temp, evp_md_ctx);
    return temp;
}

void destroy_evp_md_ctx(EVP_MD_CTX *&ptr)
{
    if(ptr != nullptr) {
        deep::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_destroy(ptr);
        ptr = nullptr;
    }
}

}

deep::cryptography::detail::openssl::evp_md_ctx::evp_md_ctx() noexcept
    : EVP_MD_CTX_ptr_{nullptr}
{
}

deep::cryptography::detail::openssl::evp_md_ctx::evp_md_ctx(EVP_MD_CTX *&&evp_md_ctx) noexcept
{
    this->EVP_MD_CTX_ptr_ = std::move(evp_md_ctx);
    evp_md_ctx = nullptr;
}

deep::cryptography::detail::openssl::evp_md_ctx::evp_md_ctx(const deep::cryptography::detail::openssl::evp_md_ctx &other)
{
    this->EVP_MD_CTX_ptr_ = evp_md_ctx_dup(other.EVP_MD_CTX_ptr_);
}

deep::cryptography::detail::openssl::evp_md_ctx::evp_md_ctx(deep::cryptography::detail::openssl::evp_md_ctx &&other) noexcept
{
    this->EVP_MD_CTX_ptr_ = std::move(other.EVP_MD_CTX_ptr_);
    other.EVP_MD_CTX_ptr_ = nullptr;
}

deep::cryptography::detail::openssl::evp_md_ctx::~evp_md_ctx()
{
    destroy_evp_md_ctx(this->EVP_MD_CTX_ptr_);
}

EVP_MD_CTX * deep::cryptography::detail::openssl::evp_md_ctx::get() const noexcept
{
    return this->EVP_MD_CTX_ptr_;
}

deep::cryptography::detail::openssl::evp_md_ctx& deep::cryptography::detail::openssl::evp_md_ctx::operator=(const deep::cryptography::detail::openssl::evp_md_ctx &other)
{
    destroy_evp_md_ctx(this->EVP_MD_CTX_ptr_);
    this->EVP_MD_CTX_ptr_ = evp_md_ctx_dup(other.EVP_MD_CTX_ptr_);
    return * this;
}

deep::cryptography::detail::openssl::evp_md_ctx& deep::cryptography::detail::openssl::evp_md_ctx::operator=(deep::cryptography::detail::openssl::evp_md_ctx &&other) noexcept
{
    destroy_evp_md_ctx(this->EVP_MD_CTX_ptr_);
    this->EVP_MD_CTX_ptr_ = std::move(other.EVP_MD_CTX_ptr_);
    other.EVP_MD_CTX_ptr_ = nullptr;
    return * this;
}
