#ifndef DEEP_JSON_VALUE_HPP_INCLUDED
#define DEEP_JSON_VALUE_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/null.hpp"
#include "deep/json/boolean.hpp"
#include "deep/json/number.hpp"
#include "deep/json/string.hpp"
#include "deep/json/array.hpp"
#include "deep/json/object.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/type_traits.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum DEEPBASE_JSON_VISIBILITY_ENUM class value_type {
    null,
    boolean,
    number,
    string,
    array,
    object
};

class DEEPBASE_JSON_VISIBILITY_CLASS value
{
public:
    struct pimpl_allocator_type;

    value() noexcept;
    value(value &&other) noexcept;
    value(const value &other);
    value(deep::json::null &&n) noexcept;
    value(const deep::json::null &n);
    value(deep::json::boolean &&b) noexcept;
    value(const deep::json::boolean &b);
    value(deep::json::number &&n) noexcept;
    value(const deep::json::number &n);
    value(deep::json::string &&s) noexcept;
    value(const deep::json::string &s);
    value(deep::json::array &&a) noexcept;
    value(const deep::json::array &a);
    value(deep::json::object &&o) noexcept;
    value(const deep::json::object &o);
    ~value();

    template <typename... Args, std::enable_if_t<std::is_constructible<deep::json::null, Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE value(Args &&... a) noexcept(std::is_nothrow_constructible<deep::json::null, Args &&...>::value)
        : value(deep::json::null(std::forward<Args>(a)...))
    {
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<deep::json::boolean, Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE value(Args &&... a) noexcept(std::is_nothrow_constructible<deep::json::boolean, Args &&...>::value)
        : value(deep::json::boolean(std::forward<Args>(a)...))
    {
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<deep::json::number, Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE value(Args &&... a) noexcept(std::is_nothrow_constructible<deep::json::number, Args &&...>::value)
        : value(deep::json::number(std::forward<Args>(a)...))
    {
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<deep::json::string, Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE value(Args &&... a) noexcept(std::is_nothrow_constructible<deep::json::string, Args &&...>::value)
        : value(deep::json::string(std::forward<Args>(a)...))
    {
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<deep::json::array, Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE value(Args &&... a) noexcept(std::is_nothrow_constructible<deep::json::array, Args &&...>::value)
        : value(deep::json::array(std::forward<Args>(a)...))
    {
    }

    template <typename... Args, std::enable_if_t<std::is_constructible<deep::json::object, Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE value(Args &&... a) noexcept(std::is_nothrow_constructible<deep::json::object, Args &&...>::value)
        : value(deep::json::object(std::forward<Args>(a)...))
    {
    }

    void swap(value &other) noexcept;

    deep::json::value_type get_type() const noexcept;

    deep::json::null to_null() const;
    deep::json::boolean to_boolean() const;
    deep::json::number to_number() const;
    deep::json::string to_string() const;
    deep::json::array to_array() const;
    deep::json::object to_object() const;

    value &operator=(value &&other) noexcept;
    value &operator=(const value &other);
    value &operator=(deep::json::null &&n) noexcept;
    value &operator=(const deep::json::null &n);
    value &operator=(deep::json::boolean &&b) noexcept;
    value &operator=(const deep::json::boolean &b);
    value &operator=(deep::json::number &&n) noexcept;
    value &operator=(const deep::json::number &n);
    value &operator=(deep::json::string &&s) noexcept;
    value &operator=(const deep::json::string &s);
    value &operator=(deep::json::array &&a) noexcept;
    value &operator=(const deep::json::array &a);
    value &operator=(deep::json::object &&o) noexcept;
    value &operator=(const deep::json::object &o);

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                std::is_assignable<deep::json::null &, T &&>::value,
                                                value &
                                            > operator=(T &&t) noexcept(std::is_nothrow_default_constructible<deep::json::null>::value && std::is_nothrow_assignable<deep::json::null &, T &&>::value)
    {
        deep::json::null j;

        j = std::forward<T>(t);

        *this = std::move(j);

        return *this;
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                std::is_assignable<deep::json::boolean &, T &&>::value,
                                                value &
                                            > operator=(T &&t) noexcept(std::is_nothrow_default_constructible<deep::json::boolean>::value &&std::is_nothrow_assignable<deep::json::boolean &, T &&>::value)
    {
        deep::json::boolean j;

        j = std::forward<T>(t);

        *this = std::move(j);

        return *this;
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                std::is_assignable<deep::json::number &, T &&>::value,
                                                value &
                                            > operator=(T &&t) noexcept(std::is_nothrow_default_constructible<deep::json::number>::value &&std::is_nothrow_assignable<deep::json::number &, T &&>::value)
    {
        deep::json::number j;

        j = std::forward<T>(t);

        *this = std::move(j);

        return *this;
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                std::is_assignable<deep::json::string &, T &&>::value,
                                                value &
                                            > operator=(T &&t) noexcept(std::is_nothrow_default_constructible<deep::json::string>::value &&std::is_nothrow_assignable<deep::json::string &, T &&>::value)
    {
        deep::json::string j;

        j = std::forward<T>(t);

        *this = std::move(j);

        return *this;
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                std::is_assignable<deep::json::array &, T &&>::value,
                                                value &
                                            > operator=(T &&t) noexcept(std::is_nothrow_default_constructible<deep::json::array>::value &&std::is_nothrow_assignable<deep::json::array &, T &&>::value)
    {
        deep::json::array j;

        j = std::forward<T>(t);

        *this = std::move(j);

        return *this;
    }

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<
                                                std::is_assignable<deep::json::object &, T &&>::value,
                                                value &
                                            > operator=(T &&t) noexcept(std::is_nothrow_default_constructible<deep::json::object>::value &&std::is_nothrow_assignable<deep::json::object &, T &&>::value)
    {
        deep::json::object j;

        j = std::forward<T>(t);

        *this = std::move(j);

        return *this;
    }

private:
    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline void swap(deep::json::value &a, deep::json::value &b) noexcept {
        a.swap(b);
    }

    deep::core::pimpl::storage<value> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_VALUE_HPP_INCLUDED */
