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

deep::core::detail::binary_encoding_algorithms::hex_encoder::~hex_encoder() = default;

deep::core::pimpl_ptr<deep::core::detail::binary_encoder_impl> deep::core::detail::binary_encoding_algorithms::hex_encoder::clone() const
{
    return deep::core::pimpl_ptr<deep::core::detail::binary_encoding_algorithms::hex_encoder>(deep::core::in_place_t(), *this);
}

std::string deep::core::detail::binary_encoding_algorithms::hex_encoder::finalize_encoded_string()
{
    return this->result_;
}

void deep::core::detail::binary_encoding_algorithms::hex_encoder::update_encoded_string(const deep::core::byte_array &decoded_data)
{
    static const char hex_bytes[] = "0123456789abcdef";

    for (unsigned long i = 0; i < decoded_data.size(); ++i) {
        this->result_ += hex_bytes[(decoded_data.data()[i] & 0xF0) >> 4];
        this->result_ += hex_bytes[decoded_data.data()[i] & 0x0F];
    }
}

deep::core::detail::binary_encoding_algorithms::hex_decoder::~hex_decoder() = default;

deep::core::byte_array deep::core::detail::binary_encoding_algorithms::hex_decoder::finalize_decoded_data()
{
    if(this->remaining_.length() > 0) {
        /* FIXME: set error */
    }

    return this->result_;
}

void deep::core::detail::binary_encoding_algorithms::hex_decoder::update_decoded_data(deep::core::string_view encoded_data)
{
    char remaining_char;
    bool has_a_remaining_char = false;

    deep::core::string_view vec[] = {this->remaining_, encoded_data};

    for (auto str : vec) {
        for (std::size_t i = 0; i < str.length(); ++i) {
            if (has_a_remaining_char) {
                unsigned char first_half = get_hex_digit_value(remaining_char);
                unsigned char second_half = get_hex_digit_value(str[i]);

                if (first_half == 0xFF || second_half == 0xFF) {
                    /* FIXME: set error */
                }

                this->result_.push_back(static_cast<unsigned char>(first_half << 4) | second_half);
                has_a_remaining_char = false;
            } else {
                remaining_char = str[i];
                has_a_remaining_char = true;
            }
        }
    }

    if (has_a_remaining_char)
        this->remaining_ = std::string(1, remaining_char);
    else
        this->remaining_.clear();
}

deep::core::pimpl_ptr<deep::core::detail::binary_decoder_impl> deep::core::detail::binary_encoding_algorithms::hex_decoder::clone() const
{
    return deep::core::pimpl_ptr<deep::core::detail::binary_encoding_algorithms::hex_decoder>(deep::core::in_place_t(), *this);
}
