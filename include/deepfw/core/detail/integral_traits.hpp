#ifndef __DEEPFW_CORE_DETAIL_INTEGRAL_TRAITS_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_INTEGRAL_TRAITS_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

#include <type_traits>
#include <limits>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {
namespace detail {
namespace integral_traits {

/* para não poluir o namespace integral_traits */
namespace impl {

template <typename T, typename U, bool HasSameSignal>
struct mb_less_than : public std::integral_constant<bool, (std::numeric_limits<T>::lowest() < std::numeric_limits<U>::lowest())> {};

template <typename T, typename U>
struct mb_less_than<T, U, false> : public std::integral_constant<bool, std::is_signed<T>::value> {};

}

template <typename T, typename U>
struct may_be_less_than : public deepfw::core::detail::integral_traits::impl::mb_less_than<T, U, std::is_unsigned<T>::value == std::is_unsigned<U>::value>
{
    static_assert(std::is_integral<T>::value && std::is_integral<U>::value, "T and U must be integral types");
};

template <typename T, typename U>
struct may_be_greater_than : public std::integral_constant<bool, ((std::numeric_limits<T>::max)() > (std::numeric_limits<U>::max)())>
{
    static_assert(std::is_integral<T>::value && std::is_integral<U>::value, "T and U must be integral types");
};

} /* integral_traits */
} /* detail */
} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_DETAIL_INTEGRAL_TRAITS_HPP_INCLUDED */
