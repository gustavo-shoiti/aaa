#ifndef DEEP_CRYPTOGRAPHY_XML_RESULTSTATUSCODE_SIGNER_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_RESULTSTATUSCODE_SIGNER_HPP_INCLUDED

#include "deep/cryptography/xml/config.hpp"
#include "deep/core/result_status.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace result_status_code {

enum class signer : int {
    template_incorreto,
    documento_invalido
};

} /* result_status_code */
} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */

namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS result_status_can_be_constructed<deep::cryptography::xml::result_status_code::signer>{ static constexpr bool value = true; };
template <> struct result_category_for_enum<deep::cryptography::xml::result_status_code::signer>{ static const deep::core::result_category& get(const deep::cryptography::xml::result_status_code::signer &) noexcept; };

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_RESULTSTATUSCODE_SIGNER_HPP_INCLUDED */
