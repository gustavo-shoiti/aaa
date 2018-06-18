#ifndef __DEEPFW_CRYPTOGRAPHY_RESULT_STATUS_CODE_CERTIFICADO_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_RESULT_STATUS_CODE_CERTIFICADO_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"
#include "deepfw/core/result_category.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {
namespace result_status_code {

enum class certificado {
    senha_invalida,
    invalido,
};

DEEPBASE_CRYPTOGRAPHYLIBRARY_FUNCTION_VISIBILITY const deepfw::core::result_category &get_result_enum_category(deepfw::cryptography::result_status_code::certificado e) noexcept;

} /* result_status_code */
} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_RESULT_STATUS_CODE_CERTIFICADO_HPP_INCLUDED */
