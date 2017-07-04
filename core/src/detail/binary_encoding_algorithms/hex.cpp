#include "deepfw/core/detail/binary_encoding_algorithms/hex.hpp"

deepfw::core::detail::binary_encoding_algorithms::hex::~hex()
{
}

std::string deepfw::core::detail::binary_encoding_algorithms::hex::finalize_encoded_string(const std::string &encoded_string, const deepfw::core::byte_array &)
{
    return encoded_string;
}

deepfw::core::byte_array deepfw::core::detail::binary_encoding_algorithms::hex::update_encoded_string(std::string &encoded_string,
                                                                                                      const deepfw::core::detail::binary_encoding_algorithm_base::data_vector *vec,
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

    return deepfw::core::byte_array();
}
