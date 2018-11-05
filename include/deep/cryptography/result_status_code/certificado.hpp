#ifndef DEEP_CRYPTOGRAPHY_RESULTSTATUSCODE_CERTIFICADO_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_RESULTSTATUSCODE_CERTIFICADO_HPP_INCLUDED

#include "deep/cryptography/config.hpp"
#include "deep/core/result_status.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result_status_code {

enum class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_ENUM certificado : int {
    senha_invalida,
    invalido,
};

} /* result_status_code */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */

namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS result_category_for_enum<deep::cryptography::result_status_code::certificado> { static const deep::core::result_category &get(const deep::cryptography::result_status_code::certificado &) noexcept; };
template <> struct result_status_can_be_constructed<deep::cryptography::result_status_code::certificado> { static constexpr bool value = true; };

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_RESULTSTATUSCODE_CERTIFICADO_HPP_INCLUDED */
