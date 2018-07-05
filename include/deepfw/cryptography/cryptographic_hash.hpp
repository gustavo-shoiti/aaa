#ifndef __DEEP_CRYPTOGRAPHY_CRYPTOGRAPHYC_HASH_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_CRYPTOGRAPHYC_HASH_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/adjust_integral.hpp"

#include "deepfw/core/pimpl.hpp"
#include "deepfw/core/result_status.hpp"

#include <string>
#include <type_traits>

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN

class DEEPFW_CRYPTOGRAPHYLIBRARY_PUBLIC cryptographic_hash
{
public:
    enum class algorithm : int {
        sha1,
        sha256,
        sha224,
        sha384,
        sha512
    };

    cryptographic_hash(const cryptographic_hash &other);
    cryptographic_hash(cryptographic_hash &&other) noexcept;
    ~cryptographic_hash();

    void reset(algorithm alg);
    void update(const std::string &str);
    void update(const deepfw::core::byte_array &ba);
    void update(const unsigned char *data, unsigned long size);
    deepfw::core::byte_array finish() const;

    algorithm get_algorithm() const; /* [C++11]: noexcept */

    static cryptographic_hash from_algorithm(algorithm algorithm, deepfw::core::result_status &rs);

    cryptographic_hash &operator=(const cryptographic_hash &other);

    template <typename T>
    inline typename std::enable_if<
               std::is_integral<
                   typename std::decay<T>::type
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
    cryptographic_hash();

    struct data;
    deepfw::core::pimpl::container<data, sizeof(void*) * 2> impl_;
};

DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_CRYPTOGRAPHYC_HASH_HPP_INCLUDED */
