#ifndef DEEP_JSON_STRING_HPP_INCLUDED
#define DEEP_JSON_STRING_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/stdlib_conversions.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/type_traits.hpp"
#include "deep/core/string_view.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class string;

template <typename T>
std::enable_if_t<deep::json::detail::is_std_string_like<T>::value, deep::json::string> make_json_string(T &&t);

template <typename T>
std::enable_if_t<
    !std::is_same<deep::core::remove_cvref_t<T>, std::nullptr_t>::value &&std::is_convertible<deep::core::remove_cvref_t<T>, const char *>::value,
    deep::json::string
> make_json_string(T &&t);

template <typename T>
std::enable_if_t<std::is_same<deep::core::remove_cvref_t<T>, deep::core::string_view>::value, deep::json::string> make_json_string(T &&sv);

deep::json::string make_json_string(const char *str, std::size_t length);

namespace detail {

template <typename T, typename... Args>
struct is_string_compatible_impl : std::false_type {};

template <typename... Args>
struct is_string_compatible_impl<deep::core::void_t<decltype(make_json_string(std::declval<Args &&>()...))>, Args...>
    : std::true_type
{
};

template <typename... Args>
struct is_string_compatible : deep::json::detail::is_string_compatible_impl<deep::core::void_t<>, Args...>
{
};

} /* detail */

class DEEPBASE_JSON_VISIBILITY_CLASS string
{
public:
    struct pimpl_allocator_type;

    string() noexcept;
    string(string &&other) noexcept;
    string(const string &other);
    ~string();

    template <typename... Args, std::enable_if_t<deep::json::detail::is_string_compatible<Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE string(Args &&... a)
        : string()
    {
        *this = make_json_string(std::forward<Args>(a)...);
    }

    const char *get_data() const noexcept;
    std::size_t get_length() const noexcept;
    bool is_empty() const noexcept;
    int compare(const string &other) const noexcept;

    void swap(string &other) noexcept;
    void assign(const char *str, std::size_t len);

    string &operator=(string &&other) noexcept;
    string &operator=(const string &other);

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<deep::json::detail::is_string_compatible<T>::value, string &> operator=(T &&s)
    {
        *this = make_json_string(std::forward<T>(s));
        return *this;
    }

private:
    DEEPBASE_JSON_VISIBILITY_HIDDEN inline friend void swap(deep::json::string &a, deep::json::string &b) noexcept {
        a.swap(b);
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN inline friend bool operator==(const deep::json::string &lhs, const deep::json::string &rhs) noexcept {
        return lhs.compare(rhs) == 0;
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN inline friend bool operator!=(const deep::json::string &lhs, const deep::json::string &rhs) noexcept {
        return !(lhs == rhs);
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN inline friend bool operator<(const deep::json::string &lhs, const deep::json::string &rhs) noexcept {
        return lhs.compare(rhs) < 0;
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN inline friend bool operator<=(const deep::json::string &lhs, const deep::json::string &rhs) noexcept {
        return !(lhs > rhs);
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN inline friend bool operator>(const deep::json::string &lhs, const deep::json::string &rhs) noexcept {
        return rhs < lhs;
    }

    DEEPBASE_JSON_VISIBILITY_HIDDEN inline friend bool operator>=(const deep::json::string &lhs, const deep::json::string &rhs) noexcept {
        return !(lhs < rhs);
    }

    deep::core::pimpl::storage<string> impl_;
};

template <typename T>
DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE std::enable_if_t<
                                              deep::json::detail::is_std_string_like<T>::value,
                                              deep::json::string
                                          > make_json_string(T &&t)
{
    deep::json::string s;

    s.assign(t.c_str(), t.length());

    return s;
}

template <typename T>
DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE std::enable_if_t<
                                              !std::is_same<deep::core::remove_cvref_t<T>, std::nullptr_t>::value && std::is_convertible<deep::core::remove_cvref_t<T>, const char *>::value,
                                              deep::json::string
                                          > make_json_string(T &&t)
{
    deep::json::string s;

    s.assign(t, std::strlen(t));

    return s;
}

template <typename T>
DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE std::enable_if_t<
                                              std::is_same<deep::core::remove_cvref_t<T>, deep::core::string_view>::value,
                                              deep::json::string
                                          > make_json_string(T &&sv)
{
    deep::json::string s;

    s.assign(sv.data(), sv.length());

    return s;
}

DEEPBASE_JSON_VISIBILITY_HIDDEN inline deep::json::string make_json_string(const char *str, std::size_t length)
{
    deep::json::string s;

    s.assign(str, length);

    return s;
}

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_STRING_HPP_INCLUDED */
