#ifndef DEEP_CORE_MATH_HPP_INCLUDED
#define DEEP_CORE_MATH_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/detail/integral_traits.hpp"

#include "deep/core/detail/compilerdetection.hpp"

#include <type_traits>
#include <cstdlib>
#include <climits>
#include <cmath>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

/*
* Antes da versão 7.1.0 do GCC havia um template declarado dentro do cmath que
* fazia com que a std::abs() sempre retornasse double quando o tipo do parâmetro
* fosse um inteiro menor do que int
*/
#if defined(DEEP_COMPILER_GCC) && DEEP_COMPILER_VERSION < DEEP_COMPILER_MAKEVERSION(7, 1, 0)
template <typename T, bool IsIntegral>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN enable_gcc_abs_workaround_impl : std::integral_constant<
                                            bool,
                                            deep::core::detail::integral_traits::may_be_greater_than<int, T>::value &&
                                            deep::core::detail::integral_traits::may_be_less_than<int, T>::value
                                        > {};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN enable_gcc_abs_workaround_impl<T, false> : std::false_type {};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN enable_gcc_abs_workaround : deep::core::detail::enable_gcc_abs_workaround_impl<T, std::is_integral<T>::value> {};
#else
template <typename T>
struct enable_gcc_abs_workaround : std::false_type {};
#endif

}

//template <typename T>
//DEEPBASE_CORE_VISIBILITY_HIDDEN
//inline int absolute_number(T n)
//{
//    return std::abs(static_cast<int>(n));
//}

template <typename T>
DEEPBASE_CORE_VISIBILITY_HIDDEN
inline decltype(std::abs(std::declval<T>())) absolute_number(T n)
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
DEEPBASE_CORE_VISIBILITY_HIDDEN
inline std::enable_if_t<
           std::is_integral<A>::value &&
           std::is_integral<B>::value &&
           std::is_integral<Result>::value,
           bool
       > add_overflow(Result *result, A a, B b) noexcept
{
#if defined(DEEP_COMPILER_GCC) || defined(DEEP_COMPILER_CLANG)
    return __builtin_add_overflow(a, b, result);
#else
#error Função não implementada para este compilador
#endif
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_MATH_HPP_INCLUDED */
