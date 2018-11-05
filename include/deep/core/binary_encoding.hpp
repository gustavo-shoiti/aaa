#ifndef DEEP_CORE_BINARY_ENCODING_HPP_INCLUDED
#define DEEP_CORE_BINARY_ENCODING_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/byte_array.hpp"
#include "deep/core/adjust_integral.hpp"

#include <string>
#include <type_traits>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_CORE_VISIBILITY_ENUM binary_encoding : int {
    hex,
    base64 /* https://tools.ietf.org/html/rfc4648 */
};

class DEEPBASE_CORE_VISIBILITY_CLASS binary_encoder
{
public:
    binary_encoder(deep::core::binary_encoding enc);
    binary_encoder(const binary_encoder &other);
    binary_encoder(binary_encoder &&other);
    ~binary_encoder();

    void add_data(const deep::core::byte_array &bin);
    void add_data(const unsigned char *data, std::size_t size);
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
            const std::size_t block_size = deep::core::adjust_integral<std::size_t>(size - bytes_added);

            this->add_data(data + bytes_added, block_size);

            bytes_added += block_size;
        }
    }

    static std::string encode(deep::core::binary_encoding enc, const deep::core::byte_array &bin);
    static std::string encode(deep::core::binary_encoding enc, const unsigned char *data, std::size_t size);

    template <typename T>
    static inline typename std::enable_if<
                      std::is_integral<
                          typename std::decay<T>::type
                      >::value,
                      std::string
                  >::type encode(deep::core::binary_encoding enc, const unsigned char *data, T size)
    {
        T bytes_added = 0;
        std::string result;

        while(bytes_added < size) {
            const std::size_t block_size = deep::core::adjust_integral<std::size_t>(size - bytes_added);

            result += deep::core::binary_encoder::encode(enc, data, block_size);

            bytes_added += block_size;
        }

        return result;
    }

    binary_encoder& operator=(binary_encoder &&other);

private:

    struct data;
    deep::core::pimpl::container<data> impl_;
};

/*
* TODO: implementar decodifição
*
* class DEEPFW_CORELIBRARY_PUBLIC binary_decoder
* {
* };
*/

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_BINARY_ENCODING_HPP_INCLUDED */
