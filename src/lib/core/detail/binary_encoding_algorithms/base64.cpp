#include "deep/core/detail/binary_encoding_algorithms/base64.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <cstring>
#include <algorithm>
#include <array>

#include <limits.h>
namespace {

const char base64_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

const unsigned char base64_reverse_map[] = {
         /* 0x?0, 0x?1, 0x?2, 0x?3, 0x?4, 0x?5, 0x?6, 0x?7, 0x?8, 0x?9, 0x?A, 0x?B, 0x?C, 0x?D, 0x?E, 0x?F */
/* 0x0? */  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
/* 0x1? */  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
/* 0x2? */  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x3E, 0xFF, 0xFF, 0xFF, 0x3F,
/* 0x3? */  0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
/* 0x4? */  0xFF, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E,
/* 0x5? */  0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
/* 0x6? */  0xFF, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
/* 0x7? */  0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

inline unsigned char deep_base64enc_get_letter_value(signed char letter)
{
    if(letter < 0)
        return 0xFF;

    if(static_cast<std::size_t>(letter) >= std::extent<decltype(base64_reverse_map)>::value)
        return 0xFF;

    return base64_reverse_map[static_cast<std::size_t>(letter)];
}

inline bool deep_base64enc_decode_group(deep::core::byte_array &decoded_data, const std::array<char, 4> &group)
{
    std::array<unsigned char, 4> letter_values{0, 0, 0, 0};
    std::size_t value_size = 0;

    //auto it = letter_values.begin();

    /**it++*/ letter_values[value_size++] = deep_base64enc_get_letter_value(group[0]);
    /**it++*/ letter_values[value_size++] = deep_base64enc_get_letter_value(group[1]);

    if(group[3] == '=') {
        if(group[2] != '=')
            /**it++*/ letter_values[value_size++] = deep_base64enc_get_letter_value(group[2]);
    } else {
        /**it++*/ letter_values[value_size++] = deep_base64enc_get_letter_value(group[2]);
        /**it++*/ letter_values[value_size++] = deep_base64enc_get_letter_value(group[3]);
    }

    for(std::size_t n = 0; n < value_size; ++n) {
        if(letter_values[n] == 0xFF)
            return false;
    }

    decoded_data.push_back(((letter_values[0] & 0x3F) << 2) | ((letter_values[1] & 0x30) >> 4));

    if(value_size > 2)
        decoded_data.push_back(((letter_values[1] & 0x0F) << 4) | ((letter_values[2] & 0x3C) >> 2));

    if(value_size > 3)
        decoded_data.push_back(((letter_values[2] & 0x03) << 6) | (letter_values[3] & 0x3F));

    return true;
}

}

deep::core::detail::binary_encoding_algorithms::base64::~base64()
{
}

std::string deep::core::detail::binary_encoding_algorithms::base64::finalize_encoded_string(const std::string &encoded_string, const deep::core::byte_array &remaining_data)
{
    if(remaining_data.empty())
        return encoded_string;

    switch(remaining_data.size()) {
    case 0:
        return encoded_string;

    case 1: {
        std::string final_string = encoded_string;
                                                                          /* remaining_data == { 11111111 } */
        final_string += base64_alphabet[(remaining_data[0] & 0xFC) >> 2]; /* 111111 */
        final_string += base64_alphabet[(remaining_data[0] & 0x03) << 4]; /* 110000 */
        final_string += "==";

        return final_string;
    }

    case 2: {
        std::string final_string = encoded_string;
                                                                                                                /* remaining_data == { 11111111 22222222 } */
        final_string += base64_alphabet[(remaining_data[0] & 0xFC) >> 2];                                       /* 111111 */
        final_string += base64_alphabet[((remaining_data[0] & 0x03) << 4) | ((remaining_data[1] & 0xF0) >> 4)]; /* 112222 */
        final_string += base64_alphabet[(remaining_data[1] & 0x0F) << 2];                                       /* 222200 */
        final_string += '=';

        return final_string;
    }

    default:
        break;
    }

    deep::core::show_message_and_exit("O método update_encoded_string() nunca pode retornar mais do que 2 bytes restantes", 1);
}

/* https://tools.ietf.org/html/rfc4648#section-4 */
deep::core::byte_array deep::core::detail::binary_encoding_algorithms::base64::update_encoded_string(std::string &encoded_string,
                                                                                                     const deep::core::detail::binary_encoding_algorithm_base::data_vector *vec,
                                                                                                     unsigned int vec_size)
{
    static const unsigned int required_input_group_length = 3;

    unsigned char input_group[required_input_group_length];
    unsigned int input_group_length = 0;

    for(unsigned int n = 0; n < vec_size; ++n) {
        const unsigned char *data_ptr = vec[n].ptr_;
        const unsigned long data_size = vec[n].size_;
        unsigned long bytes_encoded = 0;

        while(bytes_encoded < data_size) {
            const unsigned long remaining_size = data_size - bytes_encoded;
            const unsigned int input_bytes_needed = std::min(required_input_group_length - input_group_length, deep::core::adjust_integral<unsigned int>(remaining_size));

            std::memcpy(input_group + input_group_length, data_ptr + bytes_encoded, input_bytes_needed);

            bytes_encoded += input_bytes_needed;
            input_group_length += input_bytes_needed;

            if(input_group_length == required_input_group_length) {                                                 /* input_group == { 11111111 22222222 33333333 } */
                encoded_string += base64_alphabet[(input_group[0] & 0xFC) >> 2];                                    /* 111111 */
                encoded_string += base64_alphabet[((input_group[0] & 0x03) << 4) | ((input_group[1] & 0xF0) >> 4)]; /* 112222 */
                encoded_string += base64_alphabet[((input_group[1] & 0x0F) << 2) | ((input_group[2] & 0xC0) >> 6)]; /* 222233 */
                encoded_string += base64_alphabet[input_group[2] & 0x3F];                                           /* 333333 */

                input_group_length = 0;
            }
        }
    }

    return deep::core::byte_array(input_group, input_group + input_group_length);
}

deep::core::byte_array deep::core::detail::binary_encoding_algorithms::base64::finalize_decoded_data(const deep::core::byte_array &decoded_data, const std::string &remaining_string)
{
    if(remaining_string.empty())
        return decoded_data;

    if(remaining_string.length() == 4) {
        const std::array<char, 4> remaining_group{
            remaining_string[0],
            remaining_string[1],
            remaining_string[2],
            remaining_string[3]
        };

        deep::core::byte_array final_data = decoded_data;

        if(!deep_base64enc_decode_group(final_data, remaining_group)) {
            /* FIXME: set error */
            return {};
        }

        return final_data;
    }

    /* FIXME: set error */
    return {};
}

std::string deep::core::detail::binary_encoding_algorithms::base64::update_decoded_data(deep::core::byte_array &decoded_data,
                                                                                        const deep::core::detail::binary_encoding_algorithm_base::string_vector *vec,
                                                                                        unsigned int vec_size)
{
    std::array<char, 4> input_string;
    std::size_t input_string_length = 0;
    bool padding_found = false;

    for(unsigned int n = 0; n < vec_size; ++n) {
        const char *str_ptr = vec[n].ptr_;
        const std::size_t str_length = vec[n].length_;
        std::size_t chars_decoded = 0;

        while(chars_decoded < str_length) {
            if(padding_found) {
                /* FIXME: set error, the padding was found but there are more data to decode (the padding will be decoded in finalize_decoded_data()) */
            }

            const std::size_t remaining_length = str_length - chars_decoded;
            const std::size_t input_chars_needed = std::min(input_string.size() - input_string_length, remaining_length);

            std::memcpy(input_string.data() + input_string_length, str_ptr + chars_decoded, input_chars_needed);

            chars_decoded += input_chars_needed;
            input_string_length += input_chars_needed;

            if(input_string_length == input_string.size()) {
                if(input_string.back() == '=') {
                    padding_found = true;
                } else {
                    if(!deep_base64enc_decode_group(decoded_data, input_string)) {
                        /* FIXME: set error */
                    }

                    input_string_length = 0;
                }
            }
        }
    }

    return std::string(input_string.data(), input_string.data() + input_string_length);
}
