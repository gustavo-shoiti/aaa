#include "deepfw/cryptography/evp_private_key.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"

#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/binary_encoding.hpp"

#include <iostream>

namespace  {

inline EVP_PKEY * evp_pkey_from_der(const deepfw::core::byte_array &byte_array, deepfw::cryptography::evp_private_key::type type, deepfw::core::result_status &rs)
{
    EVP_PKEY * evp_pkey = nullptr;
    const unsigned char * buffer = byte_array.data();
    const unsigned char **  evp_pkey_buffer = &buffer;
    deepfw::cryptography::detail::openssl::get_functions()->d2i_PrivateKey(deepfw::cryptography::detail::openssl::to_type(type),
                                                                           &evp_pkey,
                                                                           evp_pkey_buffer,
                                                                           deepfw::core::adjust_integral<long int>(byte_array.size()));

    if(evp_pkey == nullptr)
        rs = deepfw::cryptography::detail::openssl::get_result_status();

    return evp_pkey;
}

inline EVP_PKEY * evp_pkey_from_pem(const deepfw::core::byte_array &byte_array, deepfw::core::result_status &rs)
{
    BIO * bio = nullptr;

    if(deepfw::cryptography::detail::openssl::get_functions()->BIO_write(bio, byte_array.data(), deepfw::core::adjust_integral<int>(byte_array.size())) > 0) {

        EVP_PKEY * evp_pkey = nullptr;
        evp_pkey = deepfw::cryptography::detail::openssl::get_functions()->PEM_read_bio_PrivateKey(bio, &evp_pkey, nullptr, nullptr);

        if(evp_pkey == nullptr)
            rs = deepfw::cryptography::detail::openssl::get_result_status();

        deepfw::cryptography::detail::openssl::get_functions()->BIO_free(bio);

        return evp_pkey;

    } else {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
    }

    return nullptr;
}

}

DEEPFW_DEFINE_PIMPL(deepfw::cryptography::evp_private_key, deepfw::cryptography::detail::openssl::evp_pkey)

deepfw::cryptography::evp_private_key deepfw::cryptography::evp_private_key::from_byte_array(deepfw::cryptography::encoding encoding, const deepfw::core::byte_array &bytes_certificate, deepfw::cryptography::evp_private_key::type type, deepfw::core::result_status &rs)
{
    EVP_PKEY * evp_pkey = nullptr;

    switch(encoding) {
    case deepfw::cryptography::encoding::der: evp_pkey = evp_pkey_from_der(bytes_certificate, type, rs); break;
    case deepfw::cryptography::encoding::pem: evp_pkey = evp_pkey_from_pem(bytes_certificate, rs); break;
    }

    if(rs.has_failed())
        return {};

    deepfw::cryptography::evp_private_key evp_private_key;
    deepfw::core::pimpl::construct_data(&evp_private_key, std::move(evp_pkey));

    return evp_private_key;
}

deepfw::core::byte_array deepfw::cryptography::evp_private_key::to_byte_array(deepfw::cryptography::encoding encoding, deepfw::core::result_status &rs) const
{
    switch(encoding) {
    case deepfw::cryptography::encoding::der: return deepfw::core::pimpl::get_data(this).to_der(rs);
    case deepfw::cryptography::encoding::pem: return deepfw::core::pimpl::get_data(this).to_pem(rs);
    }

    /* FIXME: unreachable */
    return {};
}

deepfw::cryptography::evp_private_key::evp_private_key()
{
}

deepfw::cryptography::evp_private_key::evp_private_key(const deepfw::cryptography::evp_private_key &other)
{
    DEEPFW_D(&other);

    /* construi com o construtor de copia de deepfw::cryptography::detail::openssl::evp_pkey */
    deepfw::core::pimpl::construct_data(this, d);
}

deepfw::cryptography::evp_private_key::evp_private_key(deepfw::cryptography::evp_private_key &&other) noexcept
{
    DEEPFW_D(&other);
    deepfw::core::pimpl::construct_data(this, std::move(d));
}

deepfw::cryptography::evp_private_key::~evp_private_key()
{
    deepfw::core::pimpl::destruct_data(this);
}

deepfw::cryptography::evp_private_key::type deepfw::cryptography::evp_private_key::get_type() const
{
    DEEPFW_D(this);
    return deepfw::cryptography::detail::openssl::to_type(d.get()->type);
}

deepfw::cryptography::evp_private_key& deepfw::cryptography::evp_private_key::operator=(const evp_private_key &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deepfw::cryptography::evp_private_key& deepfw::cryptography::evp_private_key::operator=(evp_private_key &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
