#include "deep/core/detail/binary_encoding_algorithms/hex.hpp"

namespace {

inline unsigned char get_hex_digit_value(char digit) noexcept
{
    static const unsigned char hex_mapping[] = {
             /* 0x?0, 0x?1, 0x?2, 0x?3, 0x?4, 0x?5, 0x?6, 0x?7, 0x?8, 0x?9, 0x?A, 0x?B, 0x?C, 0x?D, 0x?E, 0x?F */
    /* 0x0? */  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* 0x1? */  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* 0x2? */  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* 0x3? */  0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* 0x4? */  0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* 0x5? */  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* 0x6? */  0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    /* 0x7? */  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
    };

    if(digit < 0)
        return 0xFF;

    if(static_cast<std::size_t>(digit) >= std::extent<decltype(hex_mapping)>::value)
        return 0xFF;

    return hex_mapping[static_cast<unsigned char>(digit)];
}

}

deep::core::detail::binary_encoding_algorithms::hex::~hex()
{
}

std::string deep::core::detail::binary_encoding_algorithms::hex::finalize_encoded_string(const std::string &encoded_string, const deep::core::byte_array &)
{
    return encoded_string;
}

deep::core::byte_array deep::core::detail::binary_encoding_algorithms::hex::update_encoded_string(std::string &encoded_string,
                                                                                                  const deep::core::detail::binary_encoding_algorithm_base::data_vector *vec,
                                                                                                  unsigned int vec_size)
{
    static const char hex_bytes[] = "0123456789abcdef";

    for(unsigned int n = 0; n < vec_size; ++n) {
        const unsigned char *data_ptr = vec[n].ptr_;
        const unsigned long data_size = vec[n].size_;

        for(unsigned long i = 0; i < data_size; ++i) {
            encoded_string += hex_bytes[(data_ptr[i] & 0xF0) >> 4];
            encoded_string += hex_bytes[data_ptr[i] & 0x0F];
        }
    }

    return deep::core::byte_array();
}

deep::core::byte_array deep::core::detail::binary_encoding_algorithms::hex::finalize_decoded_data(const deep::core::byte_array &decoded_data, const std::string &remaining_string)
{
    if(remaining_string.length() > 0) {
        /* FIXME: set error */
    }

    return decoded_data;
}

std::string deep::core::detail::binary_encoding_algorithms::hex::update_decoded_data(deep::core::byte_array &decoded_data,
                                                                                     const deep::core::detail::binary_encoding_algorithm_base::string_vector *vec,
                                                                                     unsigned int vec_size)
{

    char remaining_char;
    bool has_a_remaining_char = false;

    for(unsigned int n = 0; n < vec_size; ++n) {
        const char *str_ptr = vec[n].ptr_;
        const std::size_t str_length = vec[n].length_;

        for(std::size_t i = 0; i < str_length; ++i) {
            if(has_a_remaining_char) {
                unsigned char first_half = get_hex_digit_value(remaining_char);
                unsigned char second_half = get_hex_digit_value(str_ptr[i]);

                if(first_half == 0xFF || second_half == 0xFF) {
                    /* FIXME: set error */
                }

                decoded_data.push_back(static_cast<unsigned char>(first_half << 4) | second_half);
                has_a_remaining_char = false;
            } else {
                remaining_char = str_ptr[i];
                has_a_remaining_char = true;
            }
        }
    }

    if(has_a_remaining_char)
        return std::string(1, remaining_char);

    return {};
}
