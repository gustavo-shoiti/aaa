#include "deepfw/cryptography/cryptographic_hash.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"

namespace  {

void destroy_context(EVP_MD_CTX *ctx)
{
    if(ctx != nullptr) {
        deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_destroy(ctx);
        ctx = nullptr;
    }
}

const EVP_MD * evp_md_from_algorithm(deep::cryptography::cryptographic_hash::algorithm algorithm)
{
    switch(algorithm) {
    case deep::cryptography::cryptographic_hash::algorithm::sha1:
        return deepfw::cryptography::detail::openssl::get_functions()->EVP_sha1();

    case deep::cryptography::cryptographic_hash::algorithm::sha224:
        return deepfw::cryptography::detail::openssl::get_functions()->EVP_sha224();

    case deep::cryptography::cryptographic_hash::algorithm::sha256:
        return deepfw::cryptography::detail::openssl::get_functions()->EVP_sha256();

    case deep::cryptography::cryptographic_hash::algorithm::sha384:
        return deepfw::cryptography::detail::openssl::get_functions()->EVP_sha384();

    case deep::cryptography::cryptographic_hash::algorithm::sha512:
        return deepfw::cryptography::detail::openssl::get_functions()->EVP_sha512();
    }

    return nullptr;
}

}

struct DEEPFW_CRYPTOGRAPHYLIBRARY_PRIVATE deep::cryptography::cryptographic_hash::data
{
    explicit data(EVP_MD_CTX * ctx, deep::cryptography::cryptographic_hash::algorithm algorithm)
        : ctx_(ctx),
          algorithm_(algorithm)
    {
    }

    data(const data &other) {
        this->ctx_ = nullptr;
        this->algorithm_ = other.algorithm_;

        this->reset(this->algorithm_);

        deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_copy_ex(this->ctx_, other.ctx_);
    }

    data(data &&other) noexcept {
        this->ctx_ = other.ctx_;
        this->algorithm_ = other.algorithm_;

        other.ctx_ = nullptr;
    }

    void reset(deep::cryptography::cryptographic_hash::algorithm alg) {
        destroy_context(this->ctx_);

        this->algorithm_ = alg;
        this->ctx_ = deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_create();

        if(this->ctx_ == nullptr) {
            /* FIXME: set error */
        }

        deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(this->ctx_, evp_md_from_algorithm(alg), nullptr);
    }

    void update(const unsigned char *data, unsigned long size) {
        deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestUpdate(this->ctx_, data, size);
    }

    deepfw::core::byte_array finish() const {
        unsigned char data[EVP_MAX_MD_SIZE];
        unsigned int data_size = EVP_MAX_MD_SIZE;

        if(deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestFinal_ex(this->ctx_, data, &data_size) != 1) {
            /* FIXME: set error (exception??) */
            return deepfw::core::byte_array();
        }

        return deepfw::core::byte_array(data, data + data_size);
    }

    EVP_MD_CTX *ctx_;
    deep::cryptography::cryptographic_hash::algorithm algorithm_;
};

deep::cryptography::cryptographic_hash::cryptographic_hash()
    : impl_(deepfw::core::in_place, nullptr, deep::cryptography::cryptographic_hash::algorithm::sha1)
{
}

deep::cryptography::cryptographic_hash::cryptographic_hash(const deep::cryptography::cryptographic_hash &other)
    : impl_(other.impl_)
{
}

deep::cryptography::cryptographic_hash::cryptographic_hash(deep::cryptography::cryptographic_hash &&other) noexcept = default;

deep::cryptography::cryptographic_hash::~cryptographic_hash() = default;

void deep::cryptography::cryptographic_hash::reset(deep::cryptography::cryptographic_hash::algorithm alg)
{
    this->impl_->reset(alg);
}

void deep::cryptography::cryptographic_hash::update(const std::string &str)
{
    this->update(reinterpret_cast<const unsigned char *>(str.c_str()), str.length());
}

void deep::cryptography::cryptographic_hash::update(const deepfw::core::byte_array &ba)
{
    this->update(ba.data(), ba.size());
}

void deep::cryptography::cryptographic_hash::update(const unsigned char *data, unsigned long size)
{
    this->impl_->update(data, size);
}

deepfw::core::byte_array deep::cryptography::cryptographic_hash::finish() const
{
    return this->impl_->finish();
}

deep::cryptography::cryptographic_hash::algorithm deep::cryptography::cryptographic_hash::get_algorithm() const
{
    return this->impl_->algorithm_;
}

deep::cryptography::cryptographic_hash deep::cryptography::cryptographic_hash::from_algorithm(algorithm algorithm, deepfw::core::result_status &rs)
{
    deep::cryptography::cryptographic_hash c;
    EVP_MD_CTX * ctx = deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_create();

    if(ctx == nullptr) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return {};
    }

    deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(ctx, evp_md_from_algorithm(algorithm), nullptr);

    c.impl_->ctx_ = ctx;
    c.impl_->algorithm_ = algorithm;
    return c;
}
