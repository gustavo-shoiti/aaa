#include "deepfw/core/detail/binary_encoding_algorithms/base64.hpp"
#include "deepfw/core/adjust_integral.hpp"

#include <cstring>
#include <algorithm>

namespace {

const char base64_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

}

deepfw::core::detail::binary_encoding_algorithms::base64::~base64()
{
}

std::string deepfw::core::detail::binary_encoding_algorithms::base64::finalize_encoded_string(const std::string &encoded_string, const deepfw::core::byte_array &remaining_data)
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

    /* FIXME: set error, erro interno: a this->update_encoded_string() nunca pode retornar mais do que 2 bytes restantes */
    return std::string();
}

/* https://tools.ietf.org/html/rfc4648#section-4 */
deepfw::core::byte_array deepfw::core::detail::binary_encoding_algorithms::base64::update_encoded_string(std::string &encoded_string,
                                                                                                         const deepfw::core::detail::binary_encoding_algorithm_base::data_vector *vec,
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
            const unsigned int input_bytes_needed = std::min(required_input_group_length - input_group_length, deepfw::core::adjust_integral<unsigned int>(remaining_size));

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

    return deepfw::core::byte_array(input_group, input_group + input_group_length);
}
