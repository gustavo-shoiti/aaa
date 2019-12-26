#ifndef DEEP_JSON_NUMBER_HPP_INCLUDED
#define DEEP_JSON_NUMBER_HPP_INCLUDED

#include "deep/json/config.h"

#include "deep/core/pimpl.hpp"
#include "deep/core/type_traits.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class number;

template <typename T>
std::enable_if_t<
    !std::is_same<bool, deep::core::remove_cvref_t<T>>::value &&
    std::is_integral<deep::core::remove_cvref_t<T>>::value,
    deep::json::number
> make_json_number(T &&t);

namespace detail {

template <typename T, typename... Args>
struct is_number_compatible_impl : std::false_type {};

template <typename... Args>
struct is_number_compatible_impl<deep::core::void_t<decltype(make_json_number(std::declval<Args &&>()...))>, Args...>
    : std::true_type
{
};

template <typename... Args>
struct is_number_compatible : deep::json::detail::is_number_compatible_impl<deep::core::void_t<>, Args...>
{
};

} /* detail */

class DEEPBASE_JSON_VISIBILITY_CLASS number
{
public:
    struct pimpl_allocator_type;

    number() noexcept;
    number(number &&other) noexcept;
    number(const number &other);
    ~number();

    template <typename... Args, std::enable_if_t<deep::json::detail::is_number_compatible<Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE number(Args &&... a)
        : number()
    {
        *this = make_json_number(std::forward<Args>(a)...);
    }

    void swap(number &other) noexcept;

    signed long long int get_integer() const noexcept;
    void set_integer(signed long long int n);

    number &operator=(number &&other) noexcept;
    number &operator=(const number &other);

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<deep::json::detail::is_number_compatible<T>::value, number &> operator=(T &&n) {
        *this = make_json_number(std::forward<T>(n));
        return *this;
    }

private:
    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline void swap(deep::json::number &a, deep::json::number &b) noexcept {
        a.swap(b);
    }

    /* FIXME: implementar operadores de comparação */

    deep::core::pimpl::storage<number> impl_;
};

template <typename T>
DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE std::enable_if_t<
                                              !std::is_same<bool, deep::core::remove_cvref_t<T>>::value &&
                                              std::is_integral<deep::core::remove_cvref_t<T>>::value,
                                              deep::json::number
                                          > make_json_number(T &&t)
{
    deep::json::number n;

    n.set_integer(std::forward<T>(t));

    return n;
}

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_NUMBER_HPP_INCLUDED */
