#include "deepfw/cryptography/cryptographic_hash.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"

namespace {

struct DEEPFW_CRYPTOGRAPHYLIBRARY_PRIVATE cryptographic_hash_data
{
    EVP_MD_CTX *ctx_;
    deep::cryptography::cryptographic_hash::algorithm algorithm_;
};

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

DEEPFW_DEFINE_PIMPL(deep::cryptography::cryptographic_hash, cryptographic_hash_data)

deep::cryptography::cryptographic_hash::cryptographic_hash()
{
}

deep::cryptography::cryptographic_hash::cryptographic_hash(const deep::cryptography::cryptographic_hash &other)
{
    deepfw::core::pimpl::construct_data(this, nullptr, other.get_algorithm());

    DEEPFW_D(this);

    this->reset(d.algorithm_);
    deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_copy_ex(d.ctx_, deepfw::core::pimpl::get_data(&other).ctx_);
}

deep::cryptography::cryptographic_hash::cryptographic_hash(deep::cryptography::cryptographic_hash &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
    deepfw::core::pimpl::get_data(&other).ctx_ = nullptr;
}

deep::cryptography::cryptographic_hash::~cryptographic_hash()
{
    DEEPFW_D(this);
    destroy_context(d.ctx_);
    deepfw::core::pimpl::destruct_data(this);
}

void deep::cryptography::cryptographic_hash::reset(deep::cryptography::cryptographic_hash::algorithm alg)
{
    DEEPFW_D(this);

    destroy_context(d.ctx_);

    d.algorithm_ = alg;
    d.ctx_ = deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_create();

    if(d.ctx_ == nullptr) {
        /* FIXME: set error */
    }

    deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(d.ctx_, evp_md_from_algorithm(alg), nullptr);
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
    DEEPFW_D(this);

    deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestUpdate(d.ctx_, data, size);
}

deepfw::core::byte_array deep::cryptography::cryptographic_hash::finish() const
{
    DEEPFW_D(this);

    unsigned char data[EVP_MAX_MD_SIZE];
    unsigned int data_size = EVP_MAX_MD_SIZE;

    if(deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestFinal_ex(d.ctx_, data, &data_size) != 1) {
        /* FIXME: set error (exception??) */
        return deepfw::core::byte_array();
    }

    return deepfw::core::byte_array(data, data + data_size);
}

deep::cryptography::cryptographic_hash::algorithm deep::cryptography::cryptographic_hash::get_algorithm() const
{
    DEEPFW_D(this);
    return d.algorithm_;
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

    deepfw::core::pimpl::construct_data(&c, ctx, algorithm);
    return c;
}
