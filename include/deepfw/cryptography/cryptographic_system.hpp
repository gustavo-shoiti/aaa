#ifndef __DEEP_CRYPTOGRAPHY_CRYPTOGRAPHIC_SYSTEM_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_CRYPTOGRAPHIC_SYSTEM_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"
#include "deepfw/cryptography/cryptographic_hash.hpp"
#include "deepfw/cryptography/evp_private_key.hpp"

#include "deepfw/core/byte_array.hpp"

#include "deepfw/core/pimpl.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN

class DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC cryptographic_system
{
public:
    enum class algorithm : int {
        rsa,
        dsa,
        ecdsa
    };

    cryptographic_system(const cryptographic_system &other);
    cryptographic_system(cryptographic_system &&other) noexcept;
    ~cryptographic_system();

    void update(const std::string &str, deepfw::core::result_status &rs);
    void update(const deepfw::core::byte_array &ba, deepfw::core::result_status &rs);
    void update(const unsigned char *data, unsigned long size, deepfw::core::result_status &rs);
    deepfw::core::byte_array finish(deepfw::core::result_status &rs) const;

    deep::cryptography::cryptographic_system::algorithm get_system_algorithm() const;
    deep::cryptography::cryptographic_hash::algorithm get_hash_algorithm() const;

    static cryptographic_system copy(const cryptographic_system &other, deepfw::core::result_status &rs);
    static cryptographic_system from_algorithm(algorithm system, deep::cryptography::cryptographic_hash::algorithm hash, const deepfw::cryptography::evp_private_key &private_key, deepfw::core::result_status &rs);

    void reset(algorithm system, deep::cryptography::cryptographic_hash::algorithm hash, const deepfw::cryptography::evp_private_key &private_key, deepfw::core::result_status &rs);

    cryptographic_system& operator=(const cryptographic_system &other);
    cryptographic_system& operator=(cryptographic_system &&other) noexcept;

private:
    struct data;
    cryptographic_system(const data &);
    deepfw::core::pimpl::container<data, sizeof(void*) * 2> impl_;
};

DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_CRYPTOGRAPHIC_SYSTEM_HPP_INCLUDED */
