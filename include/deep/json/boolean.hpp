#ifndef DEEP_JSON_BOOLEAN_HPP_INCLUDED
#define DEEP_JSON_BOOLEAN_HPP_INCLUDED

#include "deep/json/config.h"

#include "deep/core/type_traits.hpp"
#include "deep/core/pimpl.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class boolean;

template <typename T>
std::enable_if_t<std::is_same<bool, deep::core::remove_cvref_t<T>>::value, deep::json::boolean> make_json_boolean(T &&t);

namespace detail {

template <typename T, typename... Args>
struct is_boolean_compatible_impl : std::false_type {};

template <typename... Args>
struct is_boolean_compatible_impl<deep::core::void_t<decltype(make_json_boolean(std::declval<Args &&>()...))>, Args...>
    : std::true_type
{
};

template <typename... Args>
struct is_boolean_compatible : deep::json::detail::is_boolean_compatible_impl<deep::core::void_t<>, Args...>
{
};

} /* detail */

class DEEPBASE_JSON_VISIBILITY_CLASS boolean
{
public:
    struct pimpl_allocator_type;

    boolean() noexcept;
    boolean(boolean &&other) noexcept;
    boolean(const boolean &other);
    ~boolean();

    template <typename... Args, std::enable_if_t<deep::json::detail::is_boolean_compatible<Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE boolean(Args &&... a)
        : boolean()
    {
        *this = make_json_boolean(std::forward<Args>(a)...);
    }

    void swap(boolean &other) noexcept;

    void set_bool(bool b);
    bool get_bool() const noexcept;

    explicit operator bool() const noexcept;
    boolean &operator=(boolean &&other) noexcept;
    boolean &operator=(const boolean &other);

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, boolean &> operator=(T &&v) {
        *this = make_json_boolean(std::forward<T>(v));
        return *this;
    }

private:
    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline void swap(deep::json::boolean &a, deep::json::boolean &b) noexcept {
        a.swap(b);
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline bool operator==(const deep::json::boolean &lhs, const deep::json::boolean &rhs) noexcept {
        return lhs.get_bool() == rhs.get_bool();
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator==(const deep::json::boolean &lhs, T &&rhs) {
        return lhs.get_bool() == std::forward<T>(rhs);
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator==(T &&lhs, const deep::json::boolean &rhs) {
        return std::forward<T>(lhs) == rhs.get_bool();
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline bool operator!=(const deep::json::boolean &lhs, const deep::json::boolean &rhs) noexcept {
        return !(lhs == rhs);
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator!=(const deep::json::boolean &lhs, T &&rhs) {
        return !(lhs == std::forward<T>(rhs));
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator!=(T &&lhs, const deep::json::boolean &rhs) {
        return !(std::forward<T>(lhs) == rhs);
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline bool operator<(const deep::json::boolean &lhs, const deep::json::boolean &rhs) noexcept {
        return lhs.get_bool() < rhs.get_bool();
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator<(const deep::json::boolean &lhs, T &&rhs) {
        return lhs.get_bool() < std::forward<T>(rhs);
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator<(T &&lhs, const deep::json::boolean &rhs) {
        return std::forward<T>(lhs) < rhs.get_bool();
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline bool operator>(const deep::json::boolean &lhs, const deep::json::boolean &rhs) noexcept {
        return rhs < lhs;
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator>(const deep::json::boolean &lhs, T &&rhs) {
        return std::forward<T>(rhs) < lhs;
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator>(T &&lhs, const deep::json::boolean &rhs) {
        return rhs < std::forward<T>(lhs);
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline bool operator<=(const deep::json::boolean &lhs, const deep::json::boolean &rhs) noexcept {
        return !(lhs > rhs);
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator<=(const deep::json::boolean &lhs, T &&rhs) {
        return !(lhs > std::forward<T>(rhs));
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator<=(T &&lhs, const deep::json::boolean &rhs) {
        return !(std::forward<T>(lhs) > rhs);
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline bool operator>=(const deep::json::boolean &lhs, const deep::json::boolean &rhs) noexcept {
        return !(lhs < rhs);
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator>=(const deep::json::boolean &lhs, T &&rhs) {
        return !(lhs < std::forward<T>(rhs));
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE friend inline std::enable_if_t<deep::json::detail::is_boolean_compatible<T>::value, bool> operator>=(T &&lhs, const deep::json::boolean &rhs) {
        return !(std::forward<T>(lhs) < rhs);
    }

    deep::core::pimpl::storage<boolean> impl_;
};

template <typename T>
DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE std::enable_if_t<
                                              std::is_same<bool, deep::core::remove_cvref_t<T>>::value,
                                              deep::json::boolean
                                          > make_json_boolean(T &&t)
{
    deep::json::boolean b;

    b.set_bool(std::forward<T>(t));

    return b;
}

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_BOOLEAN_HPP_INCLUDED */
