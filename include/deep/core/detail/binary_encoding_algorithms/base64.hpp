#ifndef DEEP_CORE_DETAIL_BINARYENCODINGALGORITHMS_BASE64_HPP_INCLUDED
#define DEEP_CORE_DETAIL_BINARYENCODINGALGORITHMS_BASE64_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/detail/binary_decoder_impl.hpp"
#include "deep/core/detail/binary_encoder_impl.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace binary_encoding_algorithms {

class DEEPBASE_CORE_VISIBILITY_HIDDEN base64_encoder final : public deep::core::detail::binary_encoder_impl
{
public:
    ~base64_encoder() override;

    std::string finalize_encoded_string() override;
    void update_encoded_string(const byte_array &decoded_data) override;
    deep::core::pimpl_ptr<deep::core::detail::binary_encoder_impl> clone() const override;

private:
    std::string result_;
    deep::core::byte_array remaining_;
};

class DEEPBASE_CORE_VISIBILITY_HIDDEN base64_decoder final : public deep::core::detail::binary_decoder_impl
{
public:
    ~base64_decoder() override;

    deep::core::byte_array finalize_decoded_data() override;
    void update_decoded_data(deep::core::string_view encoded_data) override;
    deep::core::pimpl_ptr<deep::core::detail::binary_decoder_impl> clone() const override;

private:
    std::string remaining_;
    deep::core::byte_array result_;
};

} /* binary_encoding_algorithms */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_BINARYENCODINGALGORITHMS_BASE64_HPP_INCLUDED */
