#include "deep/core/detail/binary_encoding_algorithms/base64.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <cstring>
#include <algorithm>
#include <array>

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

inline unsigned char deep_base64enc_get_letter_value(char letter)
{
    if(letter < 0)
        return 0xFF;

    if(static_cast<std::size_t>(letter) >= std::extent<decltype(base64_reverse_map)>::value)
        return 0xFF;

    return base64_reverse_map[static_cast<std::size_t>(letter)];
}

inline bool deep_base64enc_encode_group(deep::core::byte_array &decoded_data, const std::array<char, 4> &group)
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

deep::core::detail::binary_encoding_algorithms::base64_encoder::~base64_encoder() = default;

std::string deep::core::detail::binary_encoding_algorithms::base64_encoder::finalize_encoded_string()
{
        if (this->remaining_.empty())
            return this->result_;

        switch (this->remaining_.size()) {
        case 0:
            return this->result_;

        case 1: {
            std::string final_string = this->result_;
                                                                                /* remaining_data == { 11111111 } */
            final_string += base64_alphabet[(this->remaining_[0] & 0xFC) >> 2]; /* 111111 */
            final_string += base64_alphabet[(this->remaining_[0] & 0x03) << 4]; /* 110000 */
            final_string += "==";

            return final_string;
        }

        case 2: {
            std::string final_string = this->result_;
                                                                                                                        /* remaining_data == { 11111111 22222222 } */
            final_string += base64_alphabet[(this->remaining_[0] & 0xFC) >> 2];                                         /* 111111 */
            final_string += base64_alphabet[((this->remaining_[0] & 0x03) << 4) | ((this->remaining_[1] & 0xF0) >> 4)]; /* 112222 */
            final_string += base64_alphabet[(this->remaining_[1] & 0x0F) << 2];                                         /* 222200 */
            final_string += '=';

            return final_string;
        }

        default:
            break;
        }

        deep::core::show_message_and_exit("O método update_encoded_string() nunca pode retornar mais do que 2 bytes restantes", 1);
}

void deep::core::detail::binary_encoding_algorithms::base64_encoder::update_encoded_string(const deep::core::byte_array &decoded_data)
{
    static const unsigned int required_input_group_length = 3;

    unsigned char input_group[required_input_group_length];
    unsigned int input_group_length = 0;

    deep::core::byte_array vec[] = {this->remaining_, decoded_data};

    for (auto ba : vec) {
        unsigned long bytes_encoded = 0;

        while (bytes_encoded < ba.size()) {
            const unsigned long remaining_size = ba.size() - bytes_encoded;
            const unsigned int input_bytes_needed = std::min(required_input_group_length - input_group_length, deep::core::adjust_integral<unsigned int>(remaining_size));

            std::memcpy(input_group + input_group_length, ba.data() + bytes_encoded, input_bytes_needed);

            bytes_encoded += input_bytes_needed;
            input_group_length += input_bytes_needed;

            if (input_group_length == required_input_group_length) {                                               /* input_group == { 11111111 22222222 33333333 } */
                this->result_ += base64_alphabet[(input_group[0] & 0xFC) >> 2];                                    /* 111111 */
                this->result_ += base64_alphabet[((input_group[0] & 0x03) << 4) | ((input_group[1] & 0xF0) >> 4)]; /* 112222 */
                this->result_ += base64_alphabet[((input_group[1] & 0x0F) << 2) | ((input_group[2] & 0xC0) >> 6)]; /* 222233 */
                this->result_ += base64_alphabet[input_group[2] & 0x3F];                                           /* 333333 */

                input_group_length = 0;
            }
        }
    }

    this->remaining_ = deep::core::byte_array(input_group, input_group + input_group_length);
}

deep::core::pimpl_ptr<deep::core::detail::binary_encoder_impl> deep::core::detail::binary_encoding_algorithms::base64_encoder::clone() const
{
    return deep::core::pimpl_ptr<deep::core::detail::binary_encoding_algorithms::base64_encoder>(deep::core::in_place_t(), *this);
}

deep::core::detail::binary_encoding_algorithms::base64_decoder::~base64_decoder() = default;

deep::core::byte_array deep::core::detail::binary_encoding_algorithms::base64_decoder::finalize_decoded_data()
{
    deep::core::byte_array result;

    if (this->remaining_.length() == 4) {
        const std::array<char, 4> remaining_group{
            this->remaining_[0],
                    this->remaining_[1],
                    this->remaining_[2],
                    this->remaining_[3]
        };

        deep::core::byte_array remaining_result;

        if (!deep_base64enc_encode_group(remaining_result, remaining_group)) {
            /* FIXME: set error */
            return {};
        }
        result = std::move(this->result_);
        result.append(remaining_result);

        this->result_.clear();
        this->remaining_.clear();

    } else if (this->remaining_.empty()) {
        result = std::move(this->result_);
        this->result_.clear();
    } else {
        /* FIXME: set error */
    }

    return result;
}

void deep::core::detail::binary_encoding_algorithms::base64_decoder::update_decoded_data(deep::core::string_view encoded_data)
{
    std::array<char, 4> input_string;
    std::size_t input_string_length = 0;
    bool padding_found = false;

    deep::core::string_view vec[] = {this->remaining_, encoded_data};

    for(auto str : vec) {
        std::size_t chars_decoded = 0;

        while(chars_decoded < str.length()) {
            if(padding_found) {
                /* FIXME: set error, the padding was found but there are more data to decode (the padding will be decoded in finalize_decoded_data()) */
            }

            const std::size_t remaining_length = str.length() - chars_decoded;
            const std::size_t input_chars_needed = std::min(input_string.size() - input_string_length, remaining_length);

            std::memcpy(input_string.data() + input_string_length, str.data() + chars_decoded, input_chars_needed);

            chars_decoded += input_chars_needed;
            input_string_length += input_chars_needed;

            if(input_string_length == input_string.size()) {
                if(input_string.back() == '=') {
                    padding_found = true;
                } else {
                    if(!deep_base64enc_encode_group(this->result_, input_string)) {
                        /* FIXME: set error */
                    }

                    input_string_length = 0;
                }
            }
        }
    }

    this->remaining_ = std::string(input_string.data(), input_string.data() + input_string_length);
}

deep::core::pimpl_ptr<deep::core::detail::binary_decoder_impl> deep::core::detail::binary_encoding_algorithms::base64_decoder::clone() const
{
    return deep::core::pimpl_ptr<deep::core::detail::binary_encoding_algorithms::base64_decoder>(deep::core::in_place_t(), *this);
}
