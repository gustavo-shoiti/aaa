#ifndef DEEP_CRYPTOGRAPHY_CRYPTOGRAPHICSYSTEM_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_CRYPTOGRAPHICSYSTEM_HPP_INCLUDED

#include "deep/cryptography/config.hpp"
#include "deep/cryptography/cryptographic_hash.hpp"
#include "deep/cryptography/evp_private_key.hpp"

#include "deep/core/byte_array.hpp"

#include "deep/core/pimpl.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS cryptographic_system
{
public:
    enum class algorithm : int {
        rsa,
        dsa,
        ecdsa
    };

    ~cryptographic_system();
    cryptographic_system(cryptographic_system &&other) noexcept;
    cryptographic_system(const cryptographic_system &other);
    cryptographic_system& operator=(cryptographic_system &&other) noexcept;
    cryptographic_system& operator=(const cryptographic_system &other);

    void update(const std::string &str, deep::core::result::status &rs);
    void update(const deep::core::byte_array &ba, deep::core::result::status &rs);
    void update(const unsigned char *data, std::size_t size, deep::core::result::status &rs);
    deep::core::byte_array finish(deep::core::result::status &rs) const;

    deep::cryptography::cryptographic_system::algorithm get_system_algorithm() const;
    deep::cryptography::cryptographic_hash::algorithm get_hash_algorithm() const;

    static cryptographic_system copy(const cryptographic_system &other, deep::core::result::status &rs);
    static cryptographic_system from_algorithm(algorithm system, deep::cryptography::cryptographic_hash::algorithm hash, const deep::cryptography::evp_private_key &private_key, deep::core::result::status &rs);

    void reset(algorithm system, deep::cryptography::cryptographic_hash::algorithm hash, const deep::cryptography::evp_private_key &private_key, deep::core::result::status &rs);

private:
    cryptographic_system();

    struct data;
    deep::core::pimpl::container<data, sizeof(void*) * 2> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_CRYPTOGRAPHICSYSTEM_HPP_INCLUDED */
