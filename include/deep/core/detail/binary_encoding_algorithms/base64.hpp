#ifndef DEEP_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_BASE64_HPP_INCLUDED
#define DEEP_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_BASE64_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/detail/binary_encoding_algorithms.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace binary_encoding_algorithms {

class DEEPBASE_CORE_VISIBILITY_HIDDEN base64 final : public deep::core::detail::binary_encoding_algorithm_base
{
public:
    ~base64() override;

    std::string finalize_encoded_string(const std::string &encoded_string, const deep::core::byte_array &remaining_data) override;
    deep::core::byte_array update_encoded_string(std::string &encoded_string,
                                                 const deep::core::detail::binary_encoding_algorithm_base::data_vector *vec,
                                                 unsigned int vec_size) override;

    deep::core::byte_array finalize_decoded_data(const byte_array &decoded_data, const std::string &remaining_string) override;
    std::string update_decoded_data(deep::core::byte_array &decoded_data,
                                    const deep::core::detail::binary_encoding_algorithm_base::string_vector *vec,
                                    unsigned int vec_size) override;
};

} /* binary_encoding_algorithms */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_BINARY_ENCODING_ALGORITHMS_BASE64_HPP_INCLUDED */
