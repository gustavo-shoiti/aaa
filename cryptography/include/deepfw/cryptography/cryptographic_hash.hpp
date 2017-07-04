#ifndef __DEEPFW_CRYPTOGRAPHY_CRYPTOGRAPHYC_HASH_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_CRYPTOGRAPHYC_HASH_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"

#include "deepfw/core/enum.hpp"
#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/type_traits.hpp"
#include "deepfw/core/adjust_integral.hpp"

#include <string>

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
    void update(const std::string &str);
    void update(const deepfw::core::byte_array &ba);
    void update(const unsigned char *data, unsigned long size);
    deepfw::core::byte_array finish();

    algorithm get_algorithm() const; /* [C++11]: noexcept */

    cryptographic_hash &operator=(const cryptographic_hash &other);

    template <typename T>
    inline typename deepfw::core::enable_if<
               deepfw::core::is_integral<
                   typename deepfw::core::decay<T>::type
               >::value
           >::type update(const unsigned char *data, T size)
    {
        T updated_size = 0;

        while(updated_size < size) {
            const unsigned long block_size = deepfw::core::adjust_integral<unsigned long>(size - updated_size);

            if(block_size == 0)
                break;

            this->update(data + updated_size, block_size);

            updated_size += block_size;
        }
    }

private:
    class impl;

    impl *impl_;
};

} /* cryptography */
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_CRYPTOGRAPHYC_HASH_HPP_INCLUDED */
