#ifndef DEEP_CORE_BINARY_ENCODING_HPP_INCLUDED
#define DEEP_CORE_BINARY_ENCODING_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/byte_array.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/type_traits.hpp"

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
    struct pimpl_allocator_type;

    binary_encoder(deep::core::binary_encoding enc);
    binary_encoder(const binary_encoder &other);
    ~binary_encoder();

    void add_data(const deep::core::byte_array &bin);
    void add_data(const unsigned char *data, std::size_t size);
    std::string finish();

    binary_encoder &operator=(const binary_encoder &other);

    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    inline std::enable_if_t<
               std::is_integral<deep::core::remove_cvref_t<T>>::value
           > add_data(const unsigned char *data, T size)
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
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    static inline std::enable_if_t<
                      std::is_integral<deep::core::remove_cvref_t<T>>::value,
                      std::string
                  > encode(deep::core::binary_encoding enc, const unsigned char *data, T size)
    {
        deep::core::binary_encoder encoder(enc);

        encoder.add_data(data, size);

        return encoder.finish();
    }

    void swap(binary_encoder &other) noexcept;

private:
    deep::core::pimpl::storage<binary_encoder> impl_;
};

class DEEPBASE_CORE_VISIBILITY_CLASS binary_decoder
{
public:
    struct pimpl_allocator_type;

    binary_decoder(deep::core::binary_encoding enc);
    binary_decoder(const binary_decoder &other);
    ~binary_decoder();

    void add_string(const std::string &str);
    void add_string(const char *str);
    void add_string(const char *str, std::size_t length);
    deep::core::byte_array finish();

    binary_decoder &operator=(const binary_decoder &other);

    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    inline std::enable_if_t<
               std::is_integral<deep::core::remove_cvref_t<T>>::value
           > add_string(const char *str, T length)
    {
        T chars_added = 0;

        while(chars_added < length) {
            const std::size_t block_length = deep::core::adjust_integral<std::size_t>(length - chars_added);

            this->add_string(str + chars_added, block_length);

            chars_added += block_length;
        }
    }

    static deep::core::byte_array decode(deep::core::binary_encoding enc, const std::string &str);
    static deep::core::byte_array decode(deep::core::binary_encoding enc, const char *str);
    static deep::core::byte_array decode(deep::core::binary_encoding enc, const char *str, std::size_t length);

    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    static inline std::enable_if_t<
                      std::is_integral<deep::core::remove_cvref_t<T>>::value,
                      deep::core::byte_array
                  > decode(deep::core::binary_encoding enc, const char *str, T length)
    {
        deep::core::binary_decoder decoder(enc);

        decoder.add_string(str, length);

        return decoder.finish();
    }

    void swap(binary_decoder &other) noexcept;

private:
    deep::core::pimpl::storage<binary_decoder> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_BINARY_ENCODING_HPP_INCLUDED */
