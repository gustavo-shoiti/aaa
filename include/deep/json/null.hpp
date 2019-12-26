#ifndef DEEP_JSON_NULL_HPP_INCLUDED
#define DEEP_JSON_NULL_HPP_INCLUDED

#include "deep/json/config.h"

#include "deep/core/type_traits.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class null;

template <typename T>
constexpr std::enable_if_t<std::is_same<deep::core::remove_cvref_t<T>, std::nullptr_t>::value, deep::json::null> make_json_null(T &&) noexcept;

namespace detail {

template <typename T, typename... Args>
struct is_null_compatible_impl : std::false_type {};

template <typename... Args>
struct is_null_compatible_impl<deep::core::void_t<decltype(make_json_null(std::declval<Args &&>()...))>, Args...>
    : std::true_type
{
};

template <typename... Args>
struct is_null_compatible : deep::json::detail::is_null_compatible_impl<deep::core::void_t<>, Args...>
{
};

} /* detail */

class DEEPBASE_JSON_VISIBILITY_HIDDEN null
{
public:
    constexpr null() noexcept = default;
    constexpr null(null &&) noexcept = default;
    constexpr null(const null &) noexcept = default;
    ~null() noexcept = default;

    template <typename... Args, std::enable_if_t<deep::json::detail::is_null_compatible<Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE null(Args &&... a)
        : null()
    {
        *this = make_json_null(std::forward<Args>(a)...);
    }

    constexpr null &operator=(null &&) noexcept = default;
    constexpr null &operator=(const null &other) noexcept = default;

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<deep::json::detail::is_null_compatible<T>::value, null &> operator=(T &&t) {
        *this = make_json_null(std::forward<T>(t));
        return *this;
    }

    constexpr bool operator==(const deep::json::null &) const noexcept { return true; }
    constexpr bool operator!=(const deep::json::null &) const noexcept { return false; }
    constexpr bool operator<(const deep::json::null &) const noexcept { return false; }
    constexpr bool operator<=(const deep::json::null &) const noexcept { return true; }
    constexpr bool operator>(const deep::json::null &) const noexcept { return false; }
    constexpr bool operator>=(const deep::json::null &) const noexcept { return true; }
};

template <typename T>
DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE constexpr std::enable_if_t<
                                                        std::is_same<
                                                            deep::core::remove_cvref_t<T>,
                                                            std::nullptr_t
                                                        >::value,
                                                        deep::json::null
                                                    > make_json_null(T &&) noexcept
{
    return {};
}

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_NULL_HPP_INCLUDED */
