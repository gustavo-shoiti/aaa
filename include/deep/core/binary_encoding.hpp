#ifndef DEEP_CORE_BINARY_ENCODING_HPP_INCLUDED
#define DEEP_CORE_BINARY_ENCODING_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/byte_array.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/pimpl_ptr.hpp"
#include "deep/core/string_view.hpp"
#include "deep/core/utility.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class binary_decoder_impl;
class binary_encoder_impl;

} /* detail */

enum class DEEPBASE_CORE_VISIBILITY_ENUM binary_encoding : int {
    hex,
    base64 /* https://tools.ietf.org/html/rfc4648 */
};

class DEEPBASE_CORE_VISIBILITY_CLASS binary_encoder
{
public:
    binary_encoder(deep::core::binary_encoding enc);
    binary_encoder(const binary_encoder &other);
    ~binary_encoder();

    void swap(binary_encoder &other) noexcept;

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

private:
    deep::core::pimpl_ptr<deep::core::detail::binary_encoder_impl> impl_;
};

class DEEPBASE_CORE_VISIBILITY_CLASS binary_decoder
{
public:
    binary_decoder(deep::core::binary_encoding enc);
    binary_decoder(const binary_decoder &other);
    ~binary_decoder();

    void swap(binary_decoder &other) noexcept;

    void add_string(deep::core::string_view str);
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

    static deep::core::byte_array decode(deep::core::binary_encoding enc, deep::core::string_view str);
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

private:
    deep::core::pimpl_ptr<deep::core::detail::binary_decoder_impl> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace std {

inline void swap(deep::core::binary_encoder &a, deep::core::binary_encoder &b) noexcept
{
    a.swap(b);
}

inline void swap(deep::core::binary_decoder &a, deep::core::binary_decoder &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_CORE_BINARY_ENCODING_HPP_INCLUDED */
