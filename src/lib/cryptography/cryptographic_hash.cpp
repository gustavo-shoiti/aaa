#include "deep/cryptography/cryptographic_hash.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/evp_md_ctx.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"
#include "deep/core/propagate_const.hpp"

#include "cryptographic_hash_p.hpp"

namespace {
    
struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN cryptographic_hash_data
{
    cryptographic_hash_data()
        : ctx_(nullptr)
    {
    }
    ~cryptographic_hash_data() = default;
    cryptographic_hash_data(cryptographic_hash_data &&other) noexcept = default;
    cryptographic_hash_data(const cryptographic_hash_data &other) = default;
    cryptographic_hash_data& operator=(cryptographic_hash_data &&) noexcept = default;
    cryptographic_hash_data& operator=(const cryptographic_hash_data &) = default;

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

        deep::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(this->ctx_.get(), deep::cryptography::evp_md_from_algorithm(alg), nullptr);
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

}

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::cryptography::cryptographic_hash::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<cryptographic_hash_data *>;

    static auto &get_storage(deep::cryptography::cryptographic_hash *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::cryptographic_hash *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::cryptographic_hash::cryptographic_hash()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::cryptographic_hash::cryptographic_hash(const deep::cryptography::cryptographic_hash &other)
    : cryptographic_hash()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new cryptographic_hash_data(*p_other.get());
    }
}

deep::cryptography::cryptographic_hash::cryptographic_hash(deep::cryptography::cryptographic_hash &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::cryptographic_hash::~cryptographic_hash()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::cryptography::cryptographic_hash::reset(deep::cryptography::cryptographic_hash::algorithm alg,
                                                   deep::core::result::stack &rs)
{
    auto &p = deep::core::pimpl::get(this);   
    p->reset(alg, rs);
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
    auto &p = deep::core::pimpl::get(this);   
    p->update(data, size);
}

deep::core::byte_array deep::cryptography::cryptographic_hash::finish(deep::core::result::stack &rs) const
{
    auto &p = deep::core::pimpl::get(this);   
    return p->finish(rs);
}

deep::cryptography::cryptographic_hash::algorithm deep::cryptography::cryptographic_hash::get_algorithm() const noexcept
{
    auto &p = deep::core::pimpl::get(this);   
    return p->algorithm_;
}

deep::cryptography::cryptographic_hash deep::cryptography::cryptographic_hash::from_algorithm(algorithm algorithm, deep::core::result::stack &rs)
{
    deep::cryptography::cryptographic_hash c;
    deep::cryptography::detail::openssl::evp_md_ctx ctx(std::move(deep::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_new()));

    if(ctx.get() == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(ctx.get(), deep::cryptography::evp_md_from_algorithm(algorithm), nullptr);

    auto &cp = deep::core::pimpl::get(&c);

    cp->ctx_ = std::move(ctx);
    cp->algorithm_ = algorithm;
    return c;
}

deep::cryptography::cryptographic_hash &deep::cryptography::cryptographic_hash::operator=(const deep::cryptography::cryptographic_hash &other)
{
    deep::cryptography::cryptographic_hash(other).swap(*this);
    return *this;
}

deep::cryptography::cryptographic_hash &deep::cryptography::cryptographic_hash::operator=(deep::cryptography::cryptographic_hash &&other) noexcept
{
    deep::cryptography::cryptographic_hash(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::cryptographic_hash::swap(deep::cryptography::cryptographic_hash &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}