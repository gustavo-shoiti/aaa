#ifndef __DEEPFW_CORE_BINARY_ENCODING_HPP_INCLUDED
#define __DEEPFW_CORE_BINARY_ENCODING_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/adjust_integral.hpp"

#include <string>
#include <type_traits>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {
namespace detail {

class binary_encoding_algorithm_base;

}

enum class binary_encoding {
    hex,
    base64 /* https://tools.ietf.org/html/rfc4648 */
};

class DEEPBASE_CORELIBRARY_CLASS_VISIBILITY binary_encoder
{
public:
    binary_encoder(deepfw::core::binary_encoding enc);
    binary_encoder(const binary_encoder &other);
    ~binary_encoder();

    void add_data(const deepfw::core::byte_array &bin);
    void add_data(const unsigned char *data, unsigned long size);
    std::string finish();

    binary_encoder &operator=(const binary_encoder &other);

    template <typename T>
    inline typename std::enable_if<
               std::is_integral<
                   typename std::decay<T>::type
               >::value
           >::type add_data(const unsigned char *data, T size)
    {
        T bytes_added = 0;

        while(bytes_added < size) {
            const unsigned long block_size = deepfw::core::adjust_integral<unsigned long>(size - bytes_added);

            this->add_data(data + bytes_added, block_size);

            bytes_added += block_size;
        }
    }

    static std::string encode(deepfw::core::binary_encoding enc, const deepfw::core::byte_array &bin);
    static std::string encode(deepfw::core::binary_encoding enc, const unsigned char *data, unsigned long size);

    template <typename T>
    static inline typename std::enable_if<
                      std::is_integral<
                          typename std::decay<T>::type
                      >::value,
                      std::string
                  >::type encode(deepfw::core::binary_encoding enc, const unsigned char *data, T size)
    {
        T bytes_added = 0;
        std::string result;

        while(bytes_added < size) {
            const unsigned long block_size = deepfw::core::adjust_integral<unsigned long>(size - bytes_added);

            result += deepfw::core::binary_encoder::encode(enc, data, block_size);

            bytes_added += block_size;
        }

        return result;
    }

private:
    std::string result_;
    deepfw::core::byte_array remaining_;
    deepfw::core::detail::binary_encoding_algorithm_base *encoding_algorithm_;
};

/*
* TODO: implementar decodifição
*
* class DEEPFW_CORELIBRARY_PUBLIC binary_decoder
* {
* };
*/

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_BINARY_ENCODING_HPP_INCLUDED */
