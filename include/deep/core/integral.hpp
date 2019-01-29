#ifndef DEEP_CORE_INTEGRAL_HPP_INCLUDED
#define DEEP_CORE_INTEGRAL_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/result/stack.hpp"
#include "deep/core/type_traits.hpp"

#include <string>
#include <limits>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN is_numeric_type_impl : std::integral_constant<bool, std::is_integral<T>::value &&
                                                                                           !std::is_same<T, bool>::value &&
                                                                                           !std::is_same<T, char>::value &&
                                                                                           !std::is_same<T, char16_t>::value &&
                                                                                           !std::is_same<T, char32_t>::value &&
                                                                                           !std::is_same<T, wchar_t>::value>
{
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_HIDDEN is_numeric_type : deep::core::detail::is_numeric_type_impl<deep::core::remove_cvref_t<T>> {};

} /* detail */

class DEEPBASE_CORE_VISIBILITY_CLASS integral_conversion_error final : public deep::core::result::category
{
public:
    static const deep::core::result::code<integral_conversion_error, 1> overflow;
    static const deep::core::result::code<integral_conversion_error, 2> invalid_value;

    ~integral_conversion_error() override;

    const char *get_name() const noexcept override;
    const char *get_message(deep::core::result::severity severity, int value) const noexcept override;

    void create(deep::core::result::stack::item &item, decltype(integral_conversion_error::overflow), const std::string &str) const;
    void create(deep::core::result::stack::item &item, decltype(integral_conversion_error::invalid_value), const std::string &str) const;

    static const integral_conversion_error &instance() noexcept;
};

template <typename T>
inline typename std::enable_if<
                    deep::core::detail::is_numeric_type<T>::value && std::is_unsigned<T>::value,
                    std::string
                >::type integral_to_string(T n, unsigned int minimum_digit_count = 0)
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

template <typename T>
DEEPBASE_CORE_VISIBILITY_HIDDEN
inline typename std::enable_if<
                    deep::core::detail::is_numeric_type<T>::value && std::is_unsigned<T>::value,
                    T
                >::type string_to_integral(const std::string &str, deep::core::result::stack &rs)
{
    const char *data = str.data();
    std::size_t remaining_length = str.length();

    while(remaining_length > 0 && *data == ' ') {
        data++;
        remaining_length--;
    }

    while(remaining_length > 0 && data[remaining_length - 1] == ' ') {
        remaining_length--;
    }

    T value = 0;

    for(; remaining_length > 0; --remaining_length, ++data) {
        const char c = *data;

        if(c < '0' || c > '9') {
            rs.assign(deep::core::integral_conversion_error::invalid_value, str);
            return 0;
        }

        constexpr auto maximum_value = std::numeric_limits<T>::max();

        if(value > (maximum_value / 10)) {
            rs.assign(deep::core::integral_conversion_error::overflow, str);
            return 0;
        }

        value *= 10;

        /* O static cast aqui é seguro porque o valor da subtração sempre tem que ser [0,9] */
        const unsigned int n = static_cast<unsigned int>(c - '0');

        if(value > (maximum_value - n)) {
            rs.assign(deep::core::integral_conversion_error::overflow, str);
            return 0;
        }

        value += n;
    }

    return value;
}

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_INTEGRAL_HPP_INCLUDED */
