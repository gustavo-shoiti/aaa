#include "deep/cryptography/cryptographic_system.hpp"

#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey.hpp"
#include "deep/cryptography/detail/openssl/evp_md_ctx.hpp"

#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"

#include "deep/core/string_form.hpp"

#include <openssl/evp.h>

namespace {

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

std::string cryptographic_system_algorithm_to_string(deep::cryptography::cryptographic_system::algorithm algorithm)
{
    switch(algorithm) {
    case deep::cryptography::cryptographic_system::algorithm::rsa:
        return "rsa";
    case deep::cryptography::cryptographic_system::algorithm::dsa:
        return "dsa";
    case deep::cryptography::cryptographic_system::algorithm::ecdsa:
        return "ecdsa";
    }

    return "algorithm nao identificado";
}

}

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::cryptography::cryptographic_system::data
{
    data()
        : evp_pkey_{nullptr},
          evp_md_ctx_{nullptr}
    {
    }

    data(deep::cryptography::detail::openssl::evp_md_ctx &&evp_md_ctx, deep::cryptography::detail::openssl::evp_pkey &&evp_pkey)
        : evp_pkey_{std::move(evp_pkey)},
          evp_md_ctx_{std::move(evp_md_ctx)}
    {
    }

    data(const data &other) = default;
    data(data &&other) noexcept = default;

    ~data() = default;

    static data initialize(deep::cryptography::cryptographic_system::algorithm system,
                           deep::cryptography::cryptographic_hash::algorithm hash,
                           const deep::cryptography::evp_private_key &private_key,
                           deep::core::result::stack &rs)
    {
        auto type_of_key = private_key.get_type();

        /* Sanity check */
        if(type_of_key == deep::cryptography::evp_private_key::type::rsa && system != deep::cryptography::cryptographic_system::algorithm::rsa) {
            rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                          {"description", "algoritmo incompativel com a chave privada"},
                          {"private-key", "rsa"},
                          {"cryptographic-algorithm", cryptographic_system_algorithm_to_string(system)}
                      });

            return {};
        } else if(type_of_key == deep::cryptography::evp_private_key::type::dsa && system != deep::cryptography::cryptographic_system::algorithm::dsa) {
            rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                          {"description", "algoritmo incompativel com a chave privada"},
                          {"private-key", "dsa"},
                          {"cryptographic-algorithm", cryptographic_system_algorithm_to_string(system)}
                      });

            return {};
        } else if(type_of_key == deep::cryptography::evp_private_key::type::ec && system != deep::cryptography::cryptographic_system::algorithm::ecdsa) {
            rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                          {"description", "algoritmo incompativel com a chave privada"},
                          {"private-key", "ec"},
                          {"cryptographic-algorithm", cryptographic_system_algorithm_to_string(system)}
                      });

            return {};
        }

        data c {
            deep::cryptography::detail::openssl::evp_md_ctx{deep::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_new()},
            deep::cryptography::detail::openssl::evp_pkey::from_evp_private_key(private_key, rs)
        };

        if(rs.has_failed())
            return {};

        if(c.evp_md_ctx_.get() != nullptr) {
            const EVP_MD * md = evp_md_from_algorithm(hash);
            if(md != nullptr) {
                int res = 0;
                if((res = deep::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(c.evp_md_ctx_.get(), md, nullptr)) == 1) {
                    if((res = deep::cryptography::detail::openssl::get_functions()->EVP_DigestSignInit(c.evp_md_ctx_.get(), nullptr, md, nullptr, c.evp_pkey_.get())) == 1) {
                        return c;
                    } else {
                        std::string str_res;
                        if (deep::core::to_string(str_res, res) != deep::core::formatter_status::success)
                            str_res = "?";

                        rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                                      {"function-name", "EVP_DigestSignInit"},
                                      {"returned-value", str_res}
                                  });

                        return {};
                    }
                } else {
                    std::string str_res;
                    if (deep::core::to_string(str_res, res) != deep::core::formatter_status::success)
                        str_res = "?";

                    rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                                  {"function-name", "EVP_DigestInit_ex"},
                                  {"returned-value", str_res}
                              });

                    return {};
                }

            } else {
                std::string str_hash;
                if (deep::core::to_string(str_hash, static_cast<int>(hash)) != deep::core::formatter_status::success)
                    str_hash = "?";

                rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                              {"function-name", "evp_md_from_algorithm"},
                              {"hash-parameter", str_hash},
                              {"returned-value", "nullptr"}
                          });

                return {};
            }

        } else {
            rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                          {"function-name", "EVP_MD_CTX_new"},
                          {"returned-value", "nullptr"}
                      });

            return {};
        }
    }

    void update(const std::string &data, deep::core::result::stack &rs) {
        this->update(reinterpret_cast<const unsigned char *>(data.data()), data.length(), rs);
    }

    void update(const deep::core::byte_array &data, deep::core::result::stack &rs) {
        this->update(data.data(), data.size(), rs);
    }

    void update(const unsigned char * data, std::size_t size, deep::core::result::stack &rs) {
        if(deep::cryptography::detail::openssl::get_functions()->EVP_DigestUpdate(this->evp_md_ctx_.get(), data, size) != 1)
            rs = deep::cryptography::detail::openssl::get_result_stack();
    }


    deep::core::byte_array finish(deep::core::result::stack &rs) const {
        std::size_t size_request = deep::core::adjust_integral<std::size_t>(deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_size(this->evp_pkey_.get()));

        deep::core::byte_array ba;
        ba.resize(deep::core::adjust_integral<std::size_t>(size_request));

        if(deep::cryptography::detail::openssl::get_functions()->EVP_DigestSignFinal(this->evp_md_ctx_.get(), ba.data(), &size_request) != 1) {
            rs = deep::cryptography::detail::openssl::get_result_stack();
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

    deep::cryptography::detail::openssl::evp_pkey evp_pkey_;
    deep::cryptography::detail::openssl::evp_md_ctx evp_md_ctx_;
};

deep::cryptography::cryptographic_system::cryptographic_system() = default;
deep::cryptography::cryptographic_system::~cryptographic_system() = default;
deep::cryptography::cryptographic_system::cryptographic_system(cryptographic_system &&) noexcept = default;
deep::cryptography::cryptographic_system::cryptographic_system(const cryptographic_system &) = default;
deep::cryptography::cryptographic_system& deep::cryptography::cryptographic_system::operator=(const deep::cryptography::cryptographic_system &other) = default;
deep::cryptography::cryptographic_system& deep::cryptography::cryptographic_system::operator=(deep::cryptography::cryptographic_system &&other) noexcept = default;

void deep::cryptography::cryptographic_system::update(const std::string &str, deep::core::result::stack &rs)
{
    this->impl_->update(str, rs);
}

void deep::cryptography::cryptographic_system::update(const deep::core::byte_array &ba, deep::core::result::stack &rs)
{
    this->impl_->update(ba, rs);
}

void deep::cryptography::cryptographic_system::update(const unsigned char *data, std::size_t size, deep::core::result::stack &rs)
{
    this->impl_->update(data, size, rs);
}

deep::core::byte_array deep::cryptography::cryptographic_system::finish(deep::core::result::stack &rs) const
{
    return this->impl_->finish(rs);
}

deep::cryptography::cryptographic_system deep::cryptography::cryptographic_system::from_algorithm(deep::cryptography::cryptographic_system::algorithm system,
                                                                                                  deep::cryptography::cryptographic_hash::algorithm hash,
                                                                                                  const deep::cryptography::evp_private_key &private_key,
                                                                                                  deep::core::result::stack &rs)
{
    deep::cryptography::cryptographic_system::data data = deep::cryptography::cryptographic_system::data::initialize(system, hash, private_key, rs);
    deep::cryptography::cryptographic_system cs;

    if(rs.has_failed()) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return cs;
    }

    cs.impl_ = data;
    return cs;
}

void deep::cryptography::cryptographic_system::reset(deep::cryptography::cryptographic_system::algorithm system,
                                                     deep::cryptography::cryptographic_hash::algorithm hash,
                                                     const deep::cryptography::evp_private_key &private_key,
                                                     deep::core::result::stack &rs)
{
    deep::cryptography::cryptographic_system::data cs(deep::cryptography::cryptographic_system::data::initialize(system, hash, private_key, rs));
    if(rs.has_failed()) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return;
    }

    this->impl_ = cs;
}
