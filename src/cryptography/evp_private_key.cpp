#include "deep/cryptography/evp_private_key.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"

#include "deep/core/adjust_integral.hpp"
#include "deep/core/binary_encoding.hpp"

#include <iostream>

namespace  {

inline EVP_PKEY * evp_pkey_from_der(const deep::core::byte_array &byte_array, deep::cryptography::evp_private_key::type type, deep::core::result::status &rs)
{
    EVP_PKEY * evp_pkey = nullptr;
    const unsigned char * buffer = byte_array.data();
    const unsigned char **  evp_pkey_buffer = &buffer;
    deep::cryptography::detail::openssl::get_functions()->d2i_PrivateKey(deep::cryptography::detail::openssl::to_type(type),
                                                                           &evp_pkey,
                                                                           evp_pkey_buffer,
                                                                           deep::core::adjust_integral<long int>(byte_array.size()));

    if(evp_pkey == nullptr)
        rs = deep::cryptography::detail::openssl::get_result_status();

    return evp_pkey;
}

inline EVP_PKEY * evp_pkey_from_pem(const deep::core::byte_array &byte_array, deep::core::result::status &rs)
{
    BIO * bio = nullptr;

    if(deep::cryptography::detail::openssl::get_functions()->BIO_write(bio, byte_array.data(), deep::core::adjust_integral<int>(byte_array.size())) > 0) {

        EVP_PKEY * evp_pkey = nullptr;
        evp_pkey = deep::cryptography::detail::openssl::get_functions()->PEM_read_bio_PrivateKey(bio, &evp_pkey, nullptr, nullptr);

        if(evp_pkey == nullptr)
            rs = deep::cryptography::detail::openssl::get_result_status();

        deep::cryptography::detail::openssl::get_functions()->BIO_free(bio);

        return evp_pkey;

    } else {
        rs = deep::cryptography::detail::openssl::get_result_status();
    }

    return nullptr;
}

}

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::cryptography::evp_private_key::data
{
    data() : evp_pkey_(nullptr) {}
    ~data() = default;

    data(data &&) noexcept = default;
    data(const data &) = default;
    data& operator=(data &&) noexcept = default;
    data& operator=(const data &) = default;

    deep::cryptography::detail::openssl::evp_pkey evp_pkey_;
};

deep::cryptography::evp_private_key::evp_private_key() = default;
deep::cryptography::evp_private_key::~evp_private_key() = default;
deep::cryptography::evp_private_key::evp_private_key(deep::cryptography::evp_private_key &&) noexcept = default;
deep::cryptography::evp_private_key::evp_private_key(const deep::cryptography::evp_private_key &) = default;
deep::cryptography::evp_private_key& deep::cryptography::evp_private_key::operator=(evp_private_key &&) noexcept = default;
deep::cryptography::evp_private_key& deep::cryptography::evp_private_key::operator=(const evp_private_key &) = default;

deep::cryptography::evp_private_key deep::cryptography::evp_private_key::from_byte_array(deep::cryptography::encoding encoding, const deep::core::byte_array &bytes_certificate, deep::cryptography::evp_private_key::type type, deep::core::result::status &rs)
{
    deep::cryptography::detail::openssl::evp_pkey evp_pkey(nullptr);

    switch(encoding) {
    case deep::cryptography::encoding::der: evp_pkey = deep::cryptography::detail::openssl::evp_pkey(std::move(evp_pkey_from_der(bytes_certificate, type, rs))); break;
    case deep::cryptography::encoding::pem: evp_pkey = deep::cryptography::detail::openssl::evp_pkey(std::move(evp_pkey_from_pem(bytes_certificate, rs))); break;
    }

    if(rs.has_failed())
        return {};

    deep::cryptography::evp_private_key evp_private_key;
    evp_private_key.impl_->evp_pkey_ = evp_pkey;

    return evp_private_key;
}

deep::core::byte_array deep::cryptography::evp_private_key::to_byte_array(deep::cryptography::encoding encoding, deep::core::result::status &rs) const
{
    switch(encoding) {
    case deep::cryptography::encoding::der: return this->impl_->evp_pkey_.to_der(rs);
    case deep::cryptography::encoding::pem: return this->impl_->evp_pkey_.to_pem(rs);
    }

    deep::core::show_message_and_exit("Valor não identificado para o enum 'deep::cryptography::encoding'", 1);
}

deep::cryptography::evp_private_key::type deep::cryptography::evp_private_key::get_type() const
{
    return deep::cryptography::detail::openssl::to_type(deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_base_id(this->impl_->evp_pkey_.get()));
}

