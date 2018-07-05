#include "deepfw/cryptography/cryptographic_system.hpp"

#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"

#include "deepfw/cryptography/detail/openssl/cryptographic_system.hpp"

#include <openssl/evp.h>

namespace {


}

DEEPFW_DEFINE_PIMPL(deep::cryptography::cryptographic_system, deep::cryptography::detail::openssl::cryptographic_system)

deep::cryptography::cryptographic_system::cryptographic_system()
{
}

deep::cryptography::cryptographic_system::cryptographic_system(const cryptographic_system &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::cryptographic_system::cryptographic_system(cryptographic_system &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::cryptographic_system::~cryptographic_system()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::cryptography::cryptographic_system::update(const std::string &str, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);
    d.update(str, rs);
}

void deep::cryptography::cryptographic_system::update(const deepfw::core::byte_array &ba, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);
    d.update(ba, rs);
}

void deep::cryptography::cryptographic_system::update(const unsigned char *data, unsigned long size, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);
    d.update(data, size, rs);
}

deepfw::core::byte_array deep::cryptography::cryptographic_system::finish(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);
    return d.finish(rs);
}

deep::cryptography::cryptographic_system deep::cryptography::cryptographic_system::from_algorithm(deep::cryptography::cryptographic_system::algorithm system,
                                                                                                  deep::cryptography::cryptographic_hash::algorithm hash,
                                                                                                  const deepfw::cryptography::evp_private_key &private_key,
                                                                                                  deepfw::core::result_status &rs)
{
    deep::cryptography::cryptographic_system c;
    auto internal_c =  deep::cryptography::detail::openssl::cryptographic_system::initialize(system, hash, private_key, rs);

    if(rs.has_failed())
        return {};

    deepfw::core::pimpl::construct_data(&c, internal_c);

    return c;
}

void deep::cryptography::cryptographic_system::reset(deep::cryptography::cryptographic_system::algorithm system,
                                                     deep::cryptography::cryptographic_hash::algorithm hash,
                                                     const deepfw::cryptography::evp_private_key &private_key,
                                                     deepfw::core::result_status &rs)
{
    DEEPFW_D(this);
    deep::cryptography::detail::openssl::cryptographic_system internal_c{deep::cryptography::detail::openssl::cryptographic_system::initialize(system, hash, private_key, rs)};
    if(rs.has_failed())
        return;

    d = internal_c;
}

deep::cryptography::cryptographic_system& deep::cryptography::cryptographic_system::operator=(const deep::cryptography::cryptographic_system &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return *this;
}

deep::cryptography::cryptographic_system& deep::cryptography::cryptographic_system::operator=(deep::cryptography::cryptographic_system &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return *this;
}
