#ifndef __DEEPFW_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HEX_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HEX_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/detail/binary_encoding_algorithms.hpp"
#include "deepfw/core/cxx_compatibility.hpp"

namespace deepfw {
namespace core {
namespace detail {
namespace binary_encoding_algorithms {

class DEEPFW_CORELIBRARY_PRIVATE hex DEEPFW_FINAL : public deepfw::core::detail::binary_encoding_algorithm_base
{
public:
    ~hex();

    std::string finalize_encoded_string(const std::string &encoded_string, const deepfw::core::byte_array &) DEEPFW_OVERRIDE;
    deepfw::core::byte_array update_encoded_string(std::string &encoded_string,
                                                   const deepfw::core::detail::binary_encoding_algorithm_base::data_vector *vec,
                                                   unsigned int vec_size) DEEPFW_OVERRIDE;
};

} /* binary_encoding_algorithms */
} /* detail */
} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HEX_HPP_INCLUDED */
