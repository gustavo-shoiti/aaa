#ifndef __DEEPFW_CORE_MATH_HPP_INCLUDED
#define __DEEPFW_CORE_MATH_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/detail/integral_traits.hpp"

#include <type_traits>
#include <cstdlib>
#include <climits>
#include <cmath>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {
namespace detail {

/*
* Antes da versão 7.1.0 do GCC havia um template declarado dentro do cmath que
* fazia com que a std::abs() sempre retornasse double quando o tipo do parâmetro
* fosse um inteiro menor do que int
*/
#if defined(DEEP_COMPILER_GCC) && DEEP_COMPILER_VERSION < DEEP_COMPILER_MAKEVERSION(7, 1, 0)
template <typename T, bool IsIntegral>
struct enable_gcc_abs_workaround_impl : std::integral_constant<
                                            bool,
                                            deepfw::core::detail::integral_traits::may_be_greater_than<int, T>::value &&
                                            deepfw::core::detail::integral_traits::may_be_less_than<int, T>::value
                                        > {};

template <typename T>
struct enable_gcc_abs_workaround_impl<T, false> : std::false_type {};

template <typename T>
struct enable_gcc_abs_workaround : deepfw::core::detail::enable_gcc_abs_workaround_impl<T, std::is_integral<T>::value> {};
#else
template <typename T>
struct enable_gcc_abs_workaround : std::false_type {};
#endif

}

template <typename T>
inline typename std::enable_if<
           deepfw::core::detail::enable_gcc_abs_workaround<T>::value,
           int
       >::type absolute_number(T n)
{
    return std::abs(static_cast<int>(n));
}

template <typename T>
inline typename std::enable_if<
           !deepfw::core::detail::enable_gcc_abs_workaround<T>::value,
           decltype(std::abs(std::declval<T>()))
       >::type absolute_number(T n)
{
    return std::abs(n);
}

template <typename T>
constexpr inline T next_power_of_2(T n) noexcept
{
    n--;

    for(std::size_t i = 1; i < (sizeof(T) * sizeof(CHAR_BIT)); i *= 2)
        n |= n >> i;

    n++;

    return n;
}

template <typename A, typename B, typename Result>
inline std::enable_if_t<
           std::is_integral<A>::value &&
           std::is_integral<B>::value &&
           std::is_integral<Result>::value,
           bool
       > add_overflow(Result *result, A a, B b) noexcept
{
#if defined(DEEP_COMPILER_GCC)
    return __builtin_add_overflow(a, b, result);
#elif defined(DEEP_COMPILER_MSVC)
    ///* FIXME: implementar */
    //(void) a;
    //(void) b;
    //(void) result;
    //return true;
    *result = a + b;
    return false;
#else
#error Função não implementada para este compilador
#endif
}

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_MATH_HPP_INCLUDED */
