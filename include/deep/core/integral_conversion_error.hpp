#ifndef DEEP_CORE_INTEGRALCONVERSIONERROR_HPP_INCLUDED
#define DEEP_CORE_INTEGRALCONVERSIONERROR_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/result_status.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_CORE_VISIBILITY_ENUM integral_conversion_error
{
    overflow,
    valor_invalido
};

template <> struct DEEPBASE_CORE_VISIBILITY_CLASS result_category_for_enum<deep::core::integral_conversion_error> { static const deep::core::result_category &get(const deep::core::integral_conversion_error &) noexcept; };
template <> struct result_status_can_be_constructed<deep::core::integral_conversion_error>{ static constexpr bool value = true; };

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_INTEGRALCONVERSIONERROR_HPP_INCLUDED */
