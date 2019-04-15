#ifndef DEEP_CORE_DETAIL_INTEGRAL_TRAITS_HPP_INCLUDED
#define DEEP_CORE_DETAIL_INTEGRAL_TRAITS_HPP_INCLUDED

#include "deep/core/config.hpp"

#include <type_traits>
#include <limits>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

/*
* Esta implementação foi feita seguindo as definições do item 3.9.1.3 da
* definição do C++14:
*
*     For each of the standard signed integer types, there exists a corresponding (but different) standard unsigned
*     integer type: “unsigned char”, “unsigned short int”, “unsigned int”, “unsigned long int”,
*     and “unsigned long long int”, each of which occupies the same amount of storage and has the same
*     alignment requirements (3.11) as the corresponding signed integer type; that is, each signed integer type
*     has the same object representation as its corresponding unsigned integer type. Likewise, for each of the
*     extended signed integer types there exists a corresponding extended unsigned integer type with the same
*     amount of storage and alignment requirements. The standard and extended unsigned integer types are
*     collectively called unsigned integer types. The range of non-negative values of a signed integer type is a
*     subrange of the corresponding unsigned integer type, and the value representation of each corresponding
*     signed/unsigned type shall be the same. The standard signed integer types and standard unsigned integer
*     types are collectively called the standard integer types, and the extended signed integer types and extended
*     unsigned integer types are collectively called the extended integer types. The signed and unsigned integer
*     types shall satisfy the constraints given in the C standard, section 5.2.4.2.1.
*/

template <typename T, bool IsIntegral> struct integral_traits_impl {};

template <typename T>
struct integral_traits_impl<T, true>
{
    static constexpr std::size_t bit_count = sizeof(T) * CHAR_BIT;
    static constexpr std::size_t byte_count = sizeof(T);

    static constexpr bool is_unsigned = std::is_unsigned<T>::value;
};

template <typename T>
struct integral_traits : deep::core::detail::integral_traits_impl<T, std::is_integral<T>::value>
{
    static_assert(std::is_integral<T>::value, "T must be an integral type");

    template <typename O>
    static constexpr bool may_be_less_than() noexcept {
        using other_traits = deep::core::detail::integral_traits<O>;

        if(integral_traits::is_unsigned)
            return !other_traits::is_unsigned;

        return other_traits::is_unsigned || integral_traits::bit_count > other_traits::bit_count;
    }

    template <typename O>
    static constexpr bool may_be_greater_than() noexcept {
        using UT = std::make_signed_t<T>;
        using UO = std::make_signed_t<O>;

        return static_cast<UT>(std::numeric_limits<T>::max()) > static_cast<UO>(std::numeric_limits<O>::max());
    }
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_INTEGRAL_TRAITS_HPP_INCLUDED */
