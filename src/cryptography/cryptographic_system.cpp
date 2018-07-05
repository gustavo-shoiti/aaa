#include "deepfw/cryptography/cryptographic_system.hpp"

#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"
#include "deepfw/cryptography/detail/openssl/evp_md_ctx.hpp"

#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"

#include <openssl/evp.h>

namespace {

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

struct DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC deep::cryptography::cryptographic_system::data
{
    data()
        : evp_pkey_{nullptr},
          evp_md_ctx_{nullptr}
    {
    }

    data(deep::cryptography::detail::openssl::evp_md_ctx &&evp_md_ctx, deepfw::cryptography::detail::openssl::evp_pkey &&evp_pkey)
        : evp_pkey_{std::move(evp_pkey)},
          evp_md_ctx_{std::move(evp_md_ctx)}
    {
    }

    data(const data &other) = default;
    data(data &&other) noexcept = default;

    ~data() = default;

    static data initialize(deep::cryptography::cryptographic_system::algorithm system,
                           deep::cryptography::cryptographic_hash::algorithm hash,
                           const deepfw::cryptography::evp_private_key &private_key,
                           deepfw::core::result_status &rs) {
        auto type_of_key = private_key.get_type();

        /* Sanity check */
        if(type_of_key == deepfw::cryptography::evp_private_key::type::rsa && system != deep::cryptography::cryptographic_system::algorithm::rsa) {
            /* FIXME: set error */
            return {};

        } else if(type_of_key == deepfw::cryptography::evp_private_key::type::dsa && system != deep::cryptography::cryptographic_system::algorithm::dsa) {
            /* FIXME: set error */
            return {};

        } else if(type_of_key == deepfw::cryptography::evp_private_key::type::ec && system != deep::cryptography::cryptographic_system::algorithm::ecdsa) {
            /* FIXME: set error */
            return {};
        }

        data c {
            deep::cryptography::detail::openssl::evp_md_ctx{deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_create()},
            deepfw::cryptography::detail::openssl::evp_pkey::from_evp_private_key(private_key, rs)
        };

        if(rs.has_failed())
            return {};

        if(c.evp_md_ctx_.get() != nullptr) {
            const EVP_MD * md = evp_md_from_algorithm(hash);
            if(md != nullptr) {
                if(deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(c.evp_md_ctx_.get(), md, nullptr) == 1) {
                    if(deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestSignInit(c.evp_md_ctx_.get(), nullptr, md, nullptr, c.evp_pkey_.get()) == 1) {
                        return c;
                    }
                }
            }
        }

        /* FIXME: set error */
        return {};
    }

    void update(const std::string &data, deepfw::core::result_status &rs) {
        this->update(reinterpret_cast<const unsigned char *>(data.data()), data.length(), rs);
    }

    void update(const deepfw::core::byte_array &data, deepfw::core::result_status &rs) {
        this->update(data.data(), data.size(), rs);
    }

    void update(const unsigned char * data, std::size_t size, deepfw::core::result_status &rs) {
        if(deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestUpdate(this->evp_md_ctx_.get(), data, size) != 1)
            rs = deepfw::cryptography::detail::openssl::get_result_status();
    }


    deepfw::core::byte_array finish(deepfw::core::result_status &rs) const {
        std::size_t size_request = deepfw::core::adjust_integral<std::size_t>(deepfw::cryptography::detail::openssl::get_functions()->EVP_PKEY_size(this->evp_pkey_.get()));

        deepfw::core::byte_array ba;
        ba.resize(deepfw::core::adjust_integral<unsigned long>(size_request));

        if(deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestSignFinal(this->evp_md_ctx_.get(), ba.data(), &size_request) != 1) {
            rs = deepfw::cryptography::detail::openssl::get_result_status();
            return {};
        }

        return ba;
    }

    data& operator=(const data &other) {
        this->evp_md_ctx_ = other.evp_md_ctx_;
        this->evp_pkey_ = other.evp_pkey_;
        return * this;
    }

    data& operator=(data &&other) noexcept {
        this->evp_md_ctx_ = std::move(other.evp_md_ctx_);
        this->evp_pkey_ = std::move(other.evp_pkey_);
        return * this;
    }

    deepfw::cryptography::detail::openssl::evp_pkey evp_pkey_;
    deep::cryptography::detail::openssl::evp_md_ctx evp_md_ctx_;
};

deep::cryptography::cryptographic_system::cryptographic_system(const data &d)
    : impl_(d)
{
}

deep::cryptography::cryptographic_system::cryptographic_system(const cryptographic_system &) = default;
deep::cryptography::cryptographic_system::cryptographic_system(cryptographic_system &&) noexcept = default;
deep::cryptography::cryptographic_system::~cryptographic_system() = default;

void deep::cryptography::cryptographic_system::update(const std::string &str, deepfw::core::result_status &rs)
{
    this->impl_->update(str, rs);
}

void deep::cryptography::cryptographic_system::update(const deepfw::core::byte_array &ba, deepfw::core::result_status &rs)
{
    this->impl_->update(ba, rs);
}

void deep::cryptography::cryptographic_system::update(const unsigned char *data, unsigned long size, deepfw::core::result_status &rs)
{
    this->impl_->update(data, size, rs);
}

deepfw::core::byte_array deep::cryptography::cryptographic_system::finish(deepfw::core::result_status &rs) const
{
    return this->impl_->finish(rs);
}

deep::cryptography::cryptographic_system deep::cryptography::cryptographic_system::from_algorithm(deep::cryptography::cryptographic_system::algorithm system,
                                                                                                  deep::cryptography::cryptographic_hash::algorithm hash,
                                                                                                  const deepfw::cryptography::evp_private_key &private_key,
                                                                                                  deepfw::core::result_status &rs)
{
    deep::cryptography::cryptographic_system::data cs(deep::cryptography::cryptographic_system::data::initialize(system, hash, private_key, rs));

    if(rs.has_failed()) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return deep::cryptography::cryptographic_system(cs);
    }

    return deep::cryptography::cryptographic_system(cs);
}

void deep::cryptography::cryptographic_system::reset(deep::cryptography::cryptographic_system::algorithm system,
                                                     deep::cryptography::cryptographic_hash::algorithm hash,
                                                     const deepfw::cryptography::evp_private_key &private_key,
                                                     deepfw::core::result_status &rs)
{
    deep::cryptography::cryptographic_system::data cs(deep::cryptography::cryptographic_system::data::initialize(system, hash, private_key, rs));
    if(rs.has_failed()) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return;
    }

    this->impl_ = cs;
}

deep::cryptography::cryptographic_system& deep::cryptography::cryptographic_system::operator=(const deep::cryptography::cryptographic_system &other) = default;
deep::cryptography::cryptographic_system& deep::cryptography::cryptographic_system::operator=(deep::cryptography::cryptographic_system &&other) noexcept = default;
