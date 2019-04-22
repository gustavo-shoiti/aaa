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
template <typename T, bool IsUnsigned = std::is_unsigned<T>::value, bool IsSmallerThanInt = deep::core::detail::integral_traits::may_be_greater_than<int, T>::value &&
                                                                                            deep::core::detail::integral_traits::may_be_less_than<int, T>::value>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE abs_base;

template <typename T, bool IsSmallerThanInt>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE abs_base<T, true, IsSmallerThanInt> {
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static auto run(T n) {
        return n;
    }
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE abs_base<T, false, true> {
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static auto run(T n) {
        return std::abs(static_cast<int>(n));
    }
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE abs_base<T, false, false> {
    DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static auto run(T n) {
        return std::abs(n);
    }
};

template <typename T, bool IsIntegral = std::is_integral<T>::value>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE abs_impl : deep::core::detail::abs_base<T>
{
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE abs_impl<T, false> : deep::core::detail::abs_base<T, false, false> {};
#else
template <typename T, bool IsUnsigned = std::is_unsigned<T>::value>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE abs_impl {
   DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static auto run(T n) {
       return n;
   }
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE abs_impl<T, false> {
   DEEPBASE_CORE_VISIBILITY_METHOD_TEMPLATECLASS static auto run(T n) {
       return std::abs(n);
   }
};
#endif

} /* detail */

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE
inline auto absolute_number(T n)
{
    return deep::core::detail::abs_impl<T>::run(n);
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE
constexpr inline T next_power_of_2(T n) noexcept
{
    n--;

    for(std::size_t i = 1; i < (sizeof(T) * sizeof(CHAR_BIT)); i *= 2)
        n |= n >> i;

    n++;

    return n;
}

template <typename A, typename B, typename Result>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE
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
//#error Função não implementada para este compilador
    *result = a + b;
    return false;
#endif
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_MATH_HPP_INCLUDED */
