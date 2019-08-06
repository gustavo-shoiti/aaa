#ifndef DEEP_CORE_DETAIL_BINARYDECODERIMPL_HPP_INCLUDED
#define DEEP_CORE_DETAIL_BINARYDECODERIMPL_HPP_INCLUDED

#include "deep/core/byte_array.hpp"
#include "deep/core/config.hpp"
#include "deep/core/pimpl_ptr.hpp"
#include "deep/core/string_view.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class DEEPBASE_CORE_VISIBILITY_HIDDEN binary_decoder_impl
{
public:
    virtual ~binary_decoder_impl();

    virtual deep::core::byte_array finalize_decoded_data() = 0;
    virtual void update_decoded_data(deep::core::string_view encoded_data) = 0;
    virtual deep::core::pimpl_ptr<binary_decoder_impl> clone() const = 0;
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_BINARYDECODERIMPL_HPP_INCLUDED */
