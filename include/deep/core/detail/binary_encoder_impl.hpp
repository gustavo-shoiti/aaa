#ifndef DEEP_CORE_DETAIL_BINARY_ENCODER_IMPL_HPP_INCLUDED
#define DEEP_CORE_DETAIL_BINARY_ENCODER_IMPL_HPP_INCLUDED

#include "deep/core/byte_array.hpp"
#include "deep/core/config.hpp"
#include "deep/core/pimpl_ptr.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class DEEPBASE_CORE_VISIBILITY_HIDDEN binary_encoder_impl
{
public:
    virtual ~binary_encoder_impl();

    virtual std::string finalize_encoded_string() = 0;
    virtual void update_encoded_string(const deep::core::byte_array &decoded_data) = 0;
    virtual deep::core::pimpl_ptr<binary_encoder_impl> clone() const = 0;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif // BINARY_ENCODER_IMPL_HPP
