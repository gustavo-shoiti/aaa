#ifndef DEEP_JSON_VALUE_HPP_INCLUDED
#define DEEP_JSON_VALUE_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl_ptr.hpp"
#include "deep/core/utility.hpp"
#include "deep/core/type_traits.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class value_impl;

} /* detail */

class null;
class string;
class boolean;
class number;
class array;
class object;

namespace detail {

template <typename... Alternatives>
struct find_best_value_type_impl;

template <typename T>
struct find_best_value_type_impl<T> {
    deep::core::type_identity_t<T> operator()(T) const noexcept;
};

template <typename T, typename... Remaining>
struct find_best_value_type_impl<T, Remaining...> : deep::json::detail::find_best_value_type_impl<Remaining...> {
    using deep::json::detail::find_best_value_type_impl<Remaining...>::operator();

    deep::core::type_identity_t<T> operator()(T) const noexcept;
};

template <typename T>
struct find_best_value_type : deep::core::invoke_result<
                                  deep::json::detail::find_best_value_type_impl<
                                      deep::json::null,
                                      deep::json::string,
                                      deep::json::boolean,
                                      deep::json::number,
                                      deep::json::array,
                                      deep::json::object
                                  >,
                                  T
                              > {};

} /* detail */

class DEEPBASE_JSON_VISIBILITY_CLASS value
{
public:
    value() noexcept;
    value(value &&other) noexcept;
    value(const value &other);
    value(deep::json::null &&v) noexcept;
    value(const deep::json::null &v);
    value(deep::json::string &&str) noexcept;
    value(const deep::json::string &str);
    value(deep::json::boolean &&b) noexcept;
    value(const deep::json::boolean &b);
    value(deep::json::number &&n) noexcept;
    value(const deep::json::number &n);
    value(deep::json::array &&a) noexcept;
    value(const deep::json::array &a);
    value(deep::json::object &&obj) noexcept;
    value(const deep::json::object &obj);
    ~value();

    template <
        typename T,
        typename SelectedType = typename deep::json::detail::find_best_value_type<T &&>::type
    > DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE value(T &&a) noexcept(std::is_nothrow_constructible<SelectedType, T &&>::value && std::is_nothrow_constructible<value, SelectedType>::value)
        : value(SelectedType(std::forward<T>(a)))
    {
    }

    void swap(value &other) noexcept;

    bool is_null() const noexcept;
    deep::json::null to_null() const;

    bool is_string() const noexcept;
    deep::json::string to_string() const;

    bool is_boolean() const noexcept;
    deep::json::boolean to_boolean() const;

    bool is_number() const noexcept;
    deep::json::number to_number() const;

    bool is_array() const noexcept;
    deep::json::array to_array() const;

    bool is_object() const noexcept;
    deep::json::object to_object() const;

    value &operator=(value &&other) noexcept;
    value &operator=(const value &other);

    template <
        typename T,
        typename SelectedType = typename deep::json::detail::find_best_value_type<T &&>::type
    > DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE value &operator=(T &&a) noexcept(std::is_nothrow_constructible<SelectedType, T &&>::value && std::is_nothrow_constructible<value, SelectedType>::value)
    {
        *this = value(SelectedType(std::forward<T>(a)));
        return *this;
    }

private:
    deep::core::pimpl_ptr<deep::json::detail::value_impl> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

namespace std {

inline void swap(deep::json::value &a, deep::json::value &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_JSON_VALUE_HPP_INCLUDED */
