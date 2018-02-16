#ifndef __DEEPFW_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HEX_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HEX_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/detail/binary_encoding_algorithms.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {
namespace detail {
namespace binary_encoding_algorithms {

class DEEPBASE_CORELIBRARY_HIDDEN hex final : public deepfw::core::detail::binary_encoding_algorithm_base
{
public:
    ~hex();

    std::string finalize_encoded_string(const std::string &encoded_string, const deepfw::core::byte_array &) override;
    deepfw::core::byte_array update_encoded_string(std::string &encoded_string,
                                                   const deepfw::core::detail::binary_encoding_algorithm_base::data_vector *vec,
                                                   unsigned int vec_size) override;
};

} /* binary_encoding_algorithms */
} /* detail */
} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_HEX_HPP_INCLUDED */
