#ifndef DEEP_CRYPTOGRAPHY_RESULTSTATUSCODE_CERTIFICADO_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_RESULTSTATUSCODE_CERTIFICADO_HPP_INCLUDED

#include "deep/cryptography/config.hpp"
#include "deep/core/result/status.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result_status_code {

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS certificado : public deep::core::result::category
{
public:
    static constexpr deep::core::result::status_code<certificado, 2> invalid{};
    static constexpr deep::core::result::status_code<certificado, 1> invalid_password{};

    ~certificado();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_invalid() noexcept;
    static deep::core::result::status_item create_invalid_password() noexcept;

private:
    friend deep::core::result::status_item;
    static certificado &instance() noexcept;
};

} /* result_status_code */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_RESULTSTATUSCODE_CERTIFICADO_HPP_INCLUDED */
