#ifndef __DEEPFW_CRYPTOGRAPHY_CRYPTOGRAPHYC_HASH_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_CRYPTOGRAPHYC_HASH_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"

#include "deepfw/core/enum.hpp"
#include "deepfw/core/byte_array.hpp"

namespace deepfw {
namespace cryptography {

class DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC cryptographic_hash
{
public:
    DEEPFW_SCOPEDENUM_BEGIN(algorithm)
        sha1
    DEEPFW_SCOPEDENUM_END(algorithm)

    cryptographic_hash(); /* [C++11]: noexcept */
    cryptographic_hash(algorithm alg);
    cryptographic_hash(const cryptographic_hash &other);
    ~cryptographic_hash();

    void reset();
    void reset(algorithm alg);
    void update(const unsigned char *data, unsigned int size);
    deepfw::core::byte_array finish();

    algorithm get_algorithm() const; /* [C++11]: noexcept */

    cryptographic_hash &operator=(const cryptographic_hash &other);

private:
    class impl;

    impl *impl_;
};

} /* cryptography */
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_CRYPTOGRAPHYC_HASH_HPP_INCLUDED */
