#include "deep/cryptography/hmac.hpp"
#include "cryptographic_hash_p.hpp"

#include "deep/cryptography/cryptographic_hash.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"
#include "deep/cryptography/detail/openssl/evp_md_ctx.hpp"

#include "deep/core/propagate_const.hpp"
#include "deep/core/scope_guard.hpp"
#include "deep/core/show_message_and_exit.hpp"

namespace
{

    constexpr const char *HMAC_NULL_EXIT_MESSAGE = "Objeto deep::cryptography::hmac nao alocado corretamente";

    struct hmac_impl
    {
        deep::cryptography::detail::openssl::evp_md_ctx ctx_ = deep::cryptography::detail::openssl::evp_md_ctx(nullptr);
        deep::cryptography::cryptographic_hash::algorithm algorithm_;
    };

}

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::cryptography::hmac::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<hmac_impl *>;

    static auto &get_storage(deep::cryptography::hmac *i) noexcept
    {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::hmac *i) noexcept
    {
        return i->impl_;
    }
};

deep::cryptography::hmac::hmac()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::hmac::~hmac()
{
    auto &d = deep::core::pimpl::get(this);
    if (d != nullptr)
    {
        delete d.get();
        d = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

deep::cryptography::hmac::hmac(hmac &&other) noexcept
    : hmac()
{
    this->swap(other);
}

deep::cryptography::hmac::hmac(const hmac &other)
    : hmac()
{
    auto &d_other = deep::core::pimpl::get(&other);
    if (d_other != nullptr)
    {
        auto &d = deep::core::pimpl::get(this);
        d = new hmac_impl(*d_other);
    }
}

deep::cryptography::hmac &deep::cryptography::hmac::operator=(deep::cryptography::hmac &&other) noexcept
{
    hmac(std::move(other)).swap(*this);
    return *this;
}

deep::cryptography::hmac &deep::cryptography::hmac::operator=(const deep::cryptography::hmac &other)
{
    hmac(other).swap(*this);
    return *this;
}

void deep::cryptography::hmac::swap(hmac &other) noexcept
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

void deep::cryptography::hmac::reset(deep::cryptography::cryptographic_hash::algorithm algorithm,
                                     const deep::core::byte_array &private_key,
                                     deep::core::result::stack &rs)
{
    *this = deep::cryptography::hmac::from_algorithm(algorithm, private_key, rs);
}

void deep::cryptography::hmac::update(const std::string &str, deep::core::result::stack &rs)
{
    return this->update(reinterpret_cast<const unsigned char *>(str.data()), str.size(), rs);
}

void deep::cryptography::hmac::update(const deep::core::byte_array &ba, deep::core::result::stack &rs)
{
    return this->update(ba.data(), ba.size(), rs);
}

void deep::cryptography::hmac::update(const unsigned char *data, std::size_t size, deep::core::result::stack &rs)
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        deep::core::show_message_and_exit(HMAC_NULL_EXIT_MESSAGE, 1);

    /*
     * A função EVP_DigestSignUpdate() é implementada como
     * uma MACRO para EVP_DigestUpdate() até openssl-1.1.1.
     * A partir da versão 3.0. da openssl ela passou a ser
     * apropriadamente implementada.
     * */
    if (deep::cryptography::detail::openssl::get_functions()->EVP_DigestSignUpdate(d->ctx_.get(), data, size) != 1)
        rs = deep::cryptography::detail::openssl::get_result_stack();
}

deep::core::byte_array deep::cryptography::hmac::finish(deep::core::result::stack &rs) const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        deep::core::show_message_and_exit(HMAC_NULL_EXIT_MESSAGE, 1);

    std::size_t size_request;
    /* Carrega size_request com o tamanho necessário para armazenar a assinatura */
    if (deep::cryptography::detail::openssl::get_functions()->EVP_DigestSignFinal(d->ctx_.get(), nullptr, &size_request) != 1)
    {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::core::byte_array sig(size_request);
    if (deep::cryptography::detail::openssl::get_functions()->EVP_DigestSignFinal(d->ctx_.get(), sig.data(), &size_request) != 1)
    {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    return sig;
}

deep::cryptography::cryptographic_hash::algorithm deep::cryptography::hmac::get_algorithm() const noexcept
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        deep::core::show_message_and_exit(HMAC_NULL_EXIT_MESSAGE, 1);

    return d->algorithm_;
}

deep::cryptography::hmac deep::cryptography::hmac::from_algorithm(deep::cryptography::cryptographic_hash::algorithm algorithm,
                                                                  const deep::core::byte_array &private_key,
                                                                  deep::core::result::stack &rs)
{
    deep::cryptography::detail::openssl::evp_md_ctx ctx(std::move(deep::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_new()));
    if (ctx.get() == nullptr)
    {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    /*
     * 15/07/2022 - Ainda precisamos distribuir nossas aplicações para Xenial
     * EVP_PKEY_new_raw_private_key() não existe nas versões disponíveis da openssl para Xenial
     */
#if OPENSSL_VERSION_NUMBER >= 0x10100000L
    EVP_PKEY *evp_pkey = deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_new_raw_private_key(EVP_PKEY_HMAC,
                                                                                                            nullptr,
                                                                                                            private_key.data(),
                                                                                                            private_key.size());
#else
    EVP_PKEY *evp_pkey = deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_new_mac_key(EVP_PKEY_HMAC, nullptr, private_key.data(), private_key.size());
#endif

    if (evp_pkey == nullptr)
    {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    auto sg = deep::core::make_scope_guard([&]()
                                           {
        deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_free(evp_pkey);
        evp_pkey = nullptr; });

    if (deep::cryptography::detail::openssl::get_functions()->EVP_DigestSignInit(ctx.get(),
                                                                                 nullptr,
                                                                                 deep::cryptography::evp_md_from_algorithm(algorithm),
                                                                                 nullptr,
                                                                                 evp_pkey) != 1)
    {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::cryptography::hmac c;
    auto &d = deep::core::pimpl::get(&c);
    d = new hmac_impl;
    d->ctx_ = std::move(ctx);
    d->algorithm_ = algorithm;

    return c;
}
