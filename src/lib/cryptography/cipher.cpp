#include "deep/cryptography/cipher.hpp"
#include "deep/cryptography/result_category.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"
#include "deep/cryptography/detail/openssl/evp_cipher_ctx.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"

#include "deep/core/propagate_const.hpp"
#include "deep/core/text_formatter.hpp"
#include "deep/core/scope_guard.hpp"

namespace {

const EVP_CIPHER *deep_cryptography_cipher_get_EVP_CIPHER(deep::cryptography::cipher::type t)
{
    switch (t) {
    case deep::cryptography::cipher::type::aes_128_cbc:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_128_cbc();
    case deep::cryptography::cipher::type::aes_128_ofb:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_128_ofb();
    case deep::cryptography::cipher::type::aes_128_ctr:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_128_ctr();
    case deep::cryptography::cipher::type::aes_128_cfb1:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_128_cfb1();
    case deep::cryptography::cipher::type::aes_128_cfb8:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_128_cfb8();
    case deep::cryptography::cipher::type::aes_128_cfb128:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_128_cfb128();
    case deep::cryptography::cipher::type::aes_192_cbc:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_192_cbc();
    case deep::cryptography::cipher::type::aes_192_ofb:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_192_ofb();
    case deep::cryptography::cipher::type::aes_192_ctr:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_192_ctr();
    case deep::cryptography::cipher::type::aes_192_cfb1:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_192_cfb1();
    case deep::cryptography::cipher::type::aes_192_cfb8:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_192_cfb8();
    case deep::cryptography::cipher::type::aes_192_cfb128:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_192_cfb128();
    case deep::cryptography::cipher::type::aes_256_cbc:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_256_cbc();
    case deep::cryptography::cipher::type::aes_256_ofb:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_256_ofb();
    case deep::cryptography::cipher::type::aes_256_ctr:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_256_ctr();
    case deep::cryptography::cipher::type::aes_256_cfb1:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_256_cfb1();
    case deep::cryptography::cipher::type::aes_256_cfb8:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_256_cfb8();
    case deep::cryptography::cipher::type::aes_256_cfb128:
        return deep::cryptography::detail::openssl::get_functions()->EVP_aes_256_cfb128();
    default:
        return nullptr;
    }
}

struct cipher_data
{
    deep::cryptography::detail::openssl::evp_cipher_ctx ctx_{deep::cryptography::detail::openssl::evp_cipher_ctx(nullptr)};
    deep::core::byte_array key_;
    deep::core::byte_array ivec_;
    deep::core::byte_array output_;
};

}

struct deep::cryptography::cipher::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<cipher_data *>;

    static auto &get_storage(deep::cryptography::cipher *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::cipher *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::cipher::cipher()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::cipher::cipher(cipher &&other) noexcept
    : cipher()
{
    auto &other_d = deep::core::pimpl::get(&other);
    if (other_d != nullptr) {
        deep::core::pimpl::get(this) = other_d.get();
        other_d = nullptr;
    }
}

deep::cryptography::cipher::~cipher()
{
    auto &d = deep::core::pimpl::get(this);
    if (d != nullptr) {
        delete d.get();
        d = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

/* static */ deep::cryptography::cipher
deep::cryptography::cipher::create_encryptor(deep::cryptography::cipher::type cipher_type,
                                             const deep::core::byte_array &key,
                                             const deep::core::byte_array &ivec,
                                             deep::core::result::stack &rs)
{
    auto evp_cipher = deep_cryptography_cipher_get_EVP_CIPHER(cipher_type);
    std::size_t expected_size = deep::cryptography::detail::openssl::get_functions()->EVP_CIPHER_key_length(evp_cipher);
    if (expected_size != key.size()) {
        rs.assign(deep::cryptography::detail::openssl::errors::generic_t(),
                  std::unordered_map<std::string, std::string>{{"deep::cryptography::cipher",
                                                                deep::core::format("Tamanho de 'key'({0}) diferente do esperado({1})", key.size(), expected_size)}});
        return {};
    }

    expected_size = deep::cryptography::detail::openssl::get_functions()->EVP_CIPHER_iv_length(evp_cipher);
    if (expected_size != ivec.size()) {
        rs.assign(deep::cryptography::detail::openssl::errors::generic_t(),
                  std::unordered_map<std::string, std::string>{{"deep::cryptography::cipher",
                                                                deep::core::format("Tamanho de 'ivec'({0}) diferente do esperado({1})", ivec.size(), expected_size)}});
        return {};
    }

    deep::cryptography::detail::openssl::evp_cipher_ctx ctx{deep::cryptography::detail::openssl::get_functions()->EVP_CIPHER_CTX_new()};
    if (ctx.get() == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::core::byte_array new_key(key);
    deep::core::byte_array new_ivec(ivec);
    new_key.append(1, 0);
    new_ivec.append(1, 0);

    if (!deep::cryptography::detail::openssl::get_functions()->EVP_CipherInit(ctx.get(), evp_cipher, new_key.data(), new_ivec.data(), 1)) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    cipher c;
    auto &d = deep::core::pimpl::get(&c);
    d = new cipher_data;
    d->ctx_ = std::move(ctx);
    d->key_ = std::move(new_key);
    d->ivec_ = std::move(new_ivec);

    return c;
}

/* static */ deep::cryptography::cipher
deep::cryptography::cipher::create_decryptor(deep::cryptography::cipher::type cipher_type,
                                             const deep::core::byte_array &key,
                                             const deep::core::byte_array &ivec,
                                             deep::core::result::stack &rs)
{
    auto evp_cipher = deep_cryptography_cipher_get_EVP_CIPHER(cipher_type);
    if (static_cast<std::size_t>(deep::cryptography::detail::openssl::get_functions()->EVP_CIPHER_key_length(evp_cipher)) != key.size()) {
        rs.push(deep::cryptography::cipher_result_code::invalid_key_length_t());
        return {};
    }

    if (static_cast<std::size_t>(deep::cryptography::detail::openssl::get_functions()->EVP_CIPHER_iv_length(evp_cipher)) != ivec.size()) {
        rs.push(deep::cryptography::cipher_result_code::invalid_iv_length_t());
        return {};
    }

    deep::cryptography::detail::openssl::evp_cipher_ctx ctx{deep::cryptography::detail::openssl::get_functions()->EVP_CIPHER_CTX_new()};
    if (ctx.get() == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::core::byte_array new_key(key);
    deep::core::byte_array new_ivec(ivec);
    new_key.append(1, 0);
    new_ivec.append(1, 0);

    if (!deep::cryptography::detail::openssl::get_functions()->EVP_CipherInit(ctx.get(), evp_cipher, new_key.data(), new_ivec.data(), 0)) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    cipher c;
    auto &d = deep::core::pimpl::get(&c);
    d = new cipher_data;
    d->ctx_ = std::move(ctx);
    d->key_ = std::move(new_key);
    d->ivec_ = std::move(new_ivec);

    return c;
}

void deep::cryptography::cipher::update(const deep::core::byte_array &value, deep::core::result::stack &rs)
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr) {
        rs.push(deep::cryptography::cipher_result_code::invalid_object_allocation_t());
        return;
    }

    int bytes_written = 0;
    auto *output_buffer = new unsigned char[value.size() + deep::cryptography::detail::openssl::get_functions()->EVP_CIPHER_CTX_block_size(d->ctx_.get())];
    auto sg = deep::core::make_scope_guard([&output_buffer]() { delete[] output_buffer; });

    if (!deep::cryptography::detail::openssl::get_functions()->EVP_CipherUpdate(d->ctx_.get(), output_buffer, &bytes_written, value.data(), value.size())) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return;
    }

    d->output_.append(&output_buffer[0], &output_buffer[bytes_written]);
}

deep::core::byte_array deep::cryptography::cipher::finish(deep::core::result::stack &rs)
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr){
        rs.push(deep::cryptography::cipher_result_code::invalid_object_allocation_t());
        return {};
    }

    int bytes_written = 0;
    auto *output_buffer = new unsigned char[deep::cryptography::detail::openssl::get_functions()->EVP_CIPHER_CTX_block_size(d->ctx_.get())];
    auto sg = deep::core::make_scope_guard([&output_buffer]() { delete[] output_buffer; });

    if (!deep::cryptography::detail::openssl::get_functions()->EVP_CipherFinal(d->ctx_.get(), output_buffer, &bytes_written)) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    d->output_.append(&output_buffer[0], &output_buffer[bytes_written]);

    return d->output_;
}
