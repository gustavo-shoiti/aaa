#include "deep/cryptography/cryptographic_hash.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/evp_md_ctx.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"

namespace  {

const EVP_MD * evp_md_from_algorithm(deep::cryptography::cryptographic_hash::algorithm algorithm)
{
    switch(algorithm) {
    case deep::cryptography::cryptographic_hash::algorithm::sha1:
        return deep::cryptography::detail::openssl::get_functions()->EVP_sha1();

    case deep::cryptography::cryptographic_hash::algorithm::sha224:
        return deep::cryptography::detail::openssl::get_functions()->EVP_sha224();

    case deep::cryptography::cryptographic_hash::algorithm::sha256:
        return deep::cryptography::detail::openssl::get_functions()->EVP_sha256();

    case deep::cryptography::cryptographic_hash::algorithm::sha384:
        return deep::cryptography::detail::openssl::get_functions()->EVP_sha384();

    case deep::cryptography::cryptographic_hash::algorithm::sha512:
        return deep::cryptography::detail::openssl::get_functions()->EVP_sha512();
    }

    return nullptr;
}

}

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::cryptography::cryptographic_hash::data
{
    data()
        : ctx_(nullptr)
    {}
    ~data() = default;
    data(data &&other) noexcept = default;
    data(const data &other) = default;
    data& operator=(data &&) noexcept = default;
    data& operator=(const data &) = default;

    void reset(deep::cryptography::cryptographic_hash::algorithm alg, deep::core::result::stack &rs) {

        this->algorithm_ = alg;
        this->ctx_ = deep::cryptography::detail::openssl::evp_md_ctx(std::move(deep::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_new()));

        if(this->ctx_.get() == nullptr) {
            rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                          {"function-name", "EVP_MD_CTX_new"},
                          {"returned-value", "nullptr"}
                      });

            return;
        }

        deep::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(this->ctx_.get(), evp_md_from_algorithm(alg), nullptr);
    }

    void update(const unsigned char *data, std::size_t size) {
        deep::cryptography::detail::openssl::get_functions()->EVP_DigestUpdate(this->ctx_.get(), data, size);
    }

    deep::core::byte_array finish(deep::core::result::stack &rs) const {
        unsigned char data[EVP_MAX_MD_SIZE];
        unsigned int data_size = EVP_MAX_MD_SIZE;

        if(deep::cryptography::detail::openssl::get_functions()->EVP_DigestFinal_ex(this->ctx_.get(), data, &data_size) != 1) {
            rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                          {"function-name", "EVP_DigestFinal_ex"},
                          {"returned-value", "!= 1"}
                      });

            return deep::core::byte_array();
        }

        return deep::core::byte_array(data, data + data_size);
    }

    deep::cryptography::detail::openssl::evp_md_ctx ctx_;
    deep::cryptography::cryptographic_hash::algorithm algorithm_;
};

deep::cryptography::cryptographic_hash::cryptographic_hash() = default;
deep::cryptography::cryptographic_hash::~cryptographic_hash() = default;
deep::cryptography::cryptographic_hash::cryptographic_hash(deep::cryptography::cryptographic_hash &&) noexcept = default;
deep::cryptography::cryptographic_hash::cryptographic_hash(const deep::cryptography::cryptographic_hash &) = default;
deep::cryptography::cryptographic_hash& deep::cryptography::cryptographic_hash::operator=(deep::cryptography::cryptographic_hash &&other) noexcept = default;
deep::cryptography::cryptographic_hash& deep::cryptography::cryptographic_hash::operator=(const deep::cryptography::cryptographic_hash &other) = default;

void deep::cryptography::cryptographic_hash::reset(deep::cryptography::cryptographic_hash::algorithm alg,
                                                   deep::core::result::stack &rs)
{
    this->impl_->reset(alg, rs);
    if(rs.has_failed())
        return;
}

void deep::cryptography::cryptographic_hash::update(const std::string &str)
{
    this->update(reinterpret_cast<const unsigned char *>(str.c_str()), str.length());
}

void deep::cryptography::cryptographic_hash::update(const deep::core::byte_array &ba)
{
    this->update(ba.data(), ba.size());
}

void deep::cryptography::cryptographic_hash::update(const unsigned char *data, std::size_t size)
{
    this->impl_->update(data, size);
}

deep::core::byte_array deep::cryptography::cryptographic_hash::finish(deep::core::result::stack &rs) const
{
    return this->impl_->finish(rs);
}

deep::cryptography::cryptographic_hash::algorithm deep::cryptography::cryptographic_hash::get_algorithm() const noexcept
{
    return this->impl_->algorithm_;
}

deep::cryptography::cryptographic_hash deep::cryptography::cryptographic_hash::from_algorithm(algorithm algorithm, deep::core::result::stack &rs)
{
    deep::cryptography::cryptographic_hash c;
    deep::cryptography::detail::openssl::evp_md_ctx ctx(std::move(deep::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_new()));

    if(ctx.get() == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(ctx.get(), evp_md_from_algorithm(algorithm), nullptr);

    c.impl_->ctx_ = std::move(ctx);
    c.impl_->algorithm_ = algorithm;
    return c;
}
