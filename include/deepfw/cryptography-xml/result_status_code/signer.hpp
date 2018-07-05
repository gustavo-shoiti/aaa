#ifndef __DEEP_CRYPTOGRAPHY_XML_RESULT_STATUS_CODE_SIGNER_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_RESULT_STATUS_CODE_SIGNER_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"
#include "deepfw/core/result_category.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace result_status_code {

enum class signer : int {
    template_incorreto,
    documento_invalido
};

DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC const deepfw::core::result_category &get_result_enum_category(deep::cryptography::xml::result_status_code::signer e) noexcept;

} /* result_status_code */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_RESULT_STATUS_CODE_SIGNER_HPP_INCLUDED */
