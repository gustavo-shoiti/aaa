#include "deep/core/detail/binary_encoding_algorithms/hex.hpp"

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
