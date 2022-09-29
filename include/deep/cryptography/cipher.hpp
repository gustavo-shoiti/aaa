#ifndef DEEP_CRYPTOGRAPHY_CIPHER_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_CIPHER_HPP_INCLUDED

#include "deep/cryptography/config.h"

#include "deep/core/byte_array.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/result/stack.hpp"

#include <string>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS cipher
{
public:
    struct pimpl_allocator_type;

    enum class type {
        aes_128_cbc,
        aes_128_ofb,
        aes_128_ctr,
        aes_128_cfb1,
        aes_128_cfb8,
        aes_128_cfb128,
        aes_192_cbc,
        aes_192_ofb,
        aes_192_ctr,
        aes_192_cfb1,
        aes_192_cfb8,
        aes_192_cfb128,
        aes_256_cbc,
        aes_256_ofb,
        aes_256_ctr,
        aes_256_cfb1,
        aes_256_cfb8,
        aes_256_cfb128,
    };

    cipher(cipher &&) noexcept;
    ~cipher();

    static cipher create_encryptor(type cipher_type, const deep::core::byte_array &key, const deep::core::byte_array &ivec, deep::core::result::stack &rs);
    static cipher create_decryptor(type cipher_type, const deep::core::byte_array &key, const deep::core::byte_array &ivec, deep::core::result::stack &rs);

    void update(const deep::core::byte_array &value, deep::core::result::stack &rs);
    deep::core::byte_array finish(deep::core::result::stack &rs);

private:
    cipher();

    deep::core::pimpl::storage<cipher> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_CIPHER_HPP_INCLUDED */
