#ifndef __DEEPFW_CORE_DETAIL_INTEGRAL_TO_STRING_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_INTEGRAL_TO_STRING_HPP_INCLUDED

#include "deepfw/core/type_traits.hpp"

#include <string>

namespace deepfw {
namespace core {
namespace detail {

template <typename T>
static typename deepfw::core::enable_if<deepfw::core::is_integral<T>::value &&
                                        deepfw::core::is_unsigned<T>::value,
                                        std::string
       >::type integral_to_string(T n, unsigned int minimum_digit_count)
{
    if(n == 0)
        return "0";

    std::string str;

    while(n > 0) {
        const T digit = n % 10;

        n /= 10;
        str += static_cast<char>('0' + digit);
    }

    while(str.size() < minimum_digit_count)
        str = '0' + str;

    return str;
}

} /* detail */
} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_DETAIL_INTEGRAL_TO_STRING_HPP_INCLUDED */
