#ifndef DEEP_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HPP_INCLUDED
#define DEEP_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/byte_array.hpp"
#include "deep/core/binary_encoding.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class DEEPBASE_CORE_VISIBILITY_HIDDEN binary_encoding_algorithm_base
{
public:
    struct data_vector {
        const unsigned char *ptr_;
        unsigned long size_;
    };

    struct string_vector {
        const char *ptr_;
        std::size_t length_;
    };

    virtual ~binary_encoding_algorithm_base();

    virtual std::string finalize_encoded_string(const std::string &encoded_string, const deep::core::byte_array &remaining_bytes) = 0;
    virtual deep::core::byte_array update_encoded_string(std::string &encoded_string, const data_vector *vec, unsigned int vec_size) = 0;

    virtual deep::core::byte_array finalize_decoded_data(const deep::core::byte_array &decoded_data, const std::string &remaining_string) = 0;
    virtual std::string update_decoded_data(deep::core::byte_array &decoded_data, const string_vector *vec, unsigned int vec_size) = 0;
};

DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::detail::binary_encoding_algorithm_base &get_binary_encoding_algorithm(deep::core::binary_encoding enc);

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HPP_INCLUDED */
