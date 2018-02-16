#ifndef __DEEPFW_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/binary_encoding.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {
namespace detail {

class DEEPBASE_CORELIBRARY_HIDDEN binary_encoding_algorithm_base
{
public:
    struct data_vector {
        const unsigned char *ptr_;
        unsigned long size_;
    };

    virtual ~binary_encoding_algorithm_base();

    virtual std::string finalize_encoded_string(const std::string &encoded_string, const deepfw::core::byte_array &remaining_bytes) = 0;
    virtual deepfw::core::byte_array update_encoded_string(std::string &encoded_string, const data_vector *vec, unsigned int vec_size) = 0;

    /*
    * TODO: implementar decodifição
    *
    * virtual deepfw::core::byte_array finalize_decoded_data(const deepfw::core::byte_array &decoded_data, const std::string &remaining_string) = 0;
    * virtual std::string update_decoded_data(deepfw::core::byte_array &decoded_data, const std::string *strings, unsigned int strings_size) = 0;
    */
};

DEEPBASE_CORELIBRARY_HIDDEN deepfw::core::detail::binary_encoding_algorithm_base &get_binary_encoding_algorithm(deepfw::core::binary_encoding enc);

} /* detail */
} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HPP_INCLUDED */
