#ifndef __DEEPFW_CORE_UTILITY_HPP_INCLUDED
#define __DEEPFW_CORE_UTILITY_HPP_INCLUDED

#include "deepfw/core/type_traits.hpp"

#include <string>

namespace deepfw {
namespace core {

template <typename T> typename deepfw::core::enable_if<deepfw::core::is_integral<T>::value &&
                                        deepfw::core::is_unsigned<T>::value,
                                        std::string>::type integral_to_string(T n, unsigned int minimum_digit_count = 0)
{
     if(n == 0 && minimum_digit_count == 0)
        return "0";

    std::string str;

    while(n > 0) {
        const T digit = n % 10;

        n /= 10;
        str.insert(0, 1, static_cast<char>('0' + digit));
    }

    while(str.length() < minimum_digit_count)
        str.insert(0, 1, '0');

    return str;
}

} /* core */
} /* deepfw */

#endif /* __DEEPFW_CORE_UTILITY_HPP_INCLUDED */
