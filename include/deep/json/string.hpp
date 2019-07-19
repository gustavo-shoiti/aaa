#ifndef DEEP_JSON_STRING_HPP_INCLUDED
#define DEEP_JSON_STRING_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl_ptr.hpp"
#include "deep/core/string_view.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/type_traits.hpp"

#include <string>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class string_impl;

} /* detail */

class value;

class DEEPBASE_JSON_VISIBILITY_CLASS string
{
    template <typename... Args>
    struct stringview_constructor_properties {
        static constexpr bool is_enabled = std::is_constructible<deep::core::string_view, Args...>::value;
        static constexpr bool must_be_explicit = false;
        static constexpr bool must_be_implicit = stringview_constructor_properties::is_enabled;
    };

    template <typename T>
    struct stringview_constructor_properties<T> {
        static constexpr bool is_enabled = !std::is_same<deep::core::remove_cvref_t<T>, string>::value &&
                                           !std::is_same<deep::core::remove_cvref_t<T>, deep::core::string_view>::value &&
                                           std::is_constructible<deep::core::string_view, T>::value;

        static constexpr bool must_be_explicit = stringview_constructor_properties::is_enabled && !std::is_convertible<T, deep::core::string_view>::value;
        static constexpr bool must_be_implicit = stringview_constructor_properties::is_enabled && std::is_convertible<T, deep::core::string_view>::value;
    };

    template <typename T>
    struct stringview_comparsion_operator_properties {
        static constexpr bool is_enabled = !std::is_same<deep::core::remove_cvref_t<T>, string>::value &&
                                           std::is_constructible<deep::core::string_view, T>::value;
    };

public:
    string() noexcept;
    string(string &&other) noexcept;
    string(const string &other);
    string(deep::core::string_view sv);
    ~string();

    template <typename... Args, std::enable_if_t<string::stringview_constructor_properties<Args &&...>::must_be_explicit, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE explicit string(Args &&... a)
        : string(deep::core::string_view(std::forward<Args>(a)...))
    {
    }

    template <typename... Args, std::enable_if_t<string::stringview_constructor_properties<Args &&...>::must_be_implicit, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE string(Args &&... a)
        : string(deep::core::string_view(std::forward<Args>(a)...))
    {
    }

    void swap(string &other) noexcept;

    const char *data() const noexcept;
    std::size_t length() const noexcept;
    std::string to_std_string() const;
    int compare(const string &other) const noexcept;
    int compare(deep::core::string_view sv) const noexcept;

    string &operator=(string &&other) noexcept;
    string &operator=(const string &other);
    string &operator=(deep::core::string_view sv);

    operator deep::core::string_view() const noexcept {
        return deep::core::string_view(this->data(), this->length());
    }

    /*** friend comparsion operators ***/
    friend bool operator==(const deep::json::string &a, const deep::json::string &b) noexcept {
        return a.compare(b) == 0;
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator==(const deep::json::string &str, T &&t) noexcept
    {
        return str.compare(deep::core::string_view(std::forward<T>(t))) == 0;
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator==(T &&t, const deep::json::string &str) noexcept
    {
        return str.compare(deep::core::string_view(std::forward<T>(t))) == 0;
    }

    friend bool operator!=(const deep::json::string &a, const deep::json::string &b) noexcept {
        return !(a == b);
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator!=(const deep::json::string &str, T &&t) noexcept
    {
        return !(str == std::forward<T>(t));
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator!=(T &&t, const deep::json::string &str) noexcept
    {
        return !(std::forward<T>(t) == str);
    }

    friend bool operator<(const deep::json::string &a, const deep::json::string &b) noexcept {
        return a.compare(b) < 0;
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator<(const deep::json::string &str, T &&t) noexcept
    {
        return str.compare(deep::core::string_view(std::forward<T>(t))) < 0;
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator<(T &&t, const deep::json::string &str) noexcept
    {
        return str.compare(deep::core::string_view(std::forward<T>(t))) > 0;
    }

    friend bool operator<=(const deep::json::string &a, const deep::json::string &b) noexcept {
        return !(b < a);
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator<=(const deep::json::string &str, T &&t) noexcept
    {
        return !(std::forward<T>(t) < str);
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator<=(T &&t, const deep::json::string &str) noexcept
    {
        return !(str < std::forward<T>(t));
    }

    friend bool operator>(const deep::json::string &a, const deep::json::string &b) noexcept {
        return b < a;
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator>(const deep::json::string &str, T &&t) noexcept
    {
        return std::forward<T>(t) < str;
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator>(T &&t, const deep::json::string &str) noexcept
    {
        return str < std::forward<T>(t);
    }

    friend bool operator>=(const deep::json::string &a, const deep::json::string &b) noexcept {
        return !(a < b);
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator>=(const deep::json::string &str, T &&t) noexcept
    {
        return !(str < std::forward<T>(t));
    }

    template <typename T>
    friend std::enable_if_t<
               string::stringview_comparsion_operator_properties<T>::is_enabled,
               bool
           > operator>=(T &&t, const deep::json::string &str) noexcept
    {
        return !(std::forward<T>(t) < str);
    }

private:
    friend class deep::json::value;

    deep::core::pimpl_ptr<deep::json::detail::string_impl> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

namespace std {

inline void swap(deep::json::string &a, deep::json::string &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_JSON_STRING_HPP_INCLUDED */
