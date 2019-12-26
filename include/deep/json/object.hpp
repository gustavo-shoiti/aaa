#ifndef DEEP_JSON_OBJECT_HPP_INCLUDED
#define DEEP_JSON_OBJECT_HPP_INCLUDED

#include "deep/json/config.h"
#include "deep/json/string.hpp"
#include "deep/json/stdlib_conversions.hpp"

#include "deep/core/pimpl.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class value;

class DEEPBASE_JSON_VISIBILITY_CLASS object_member
{
public:
    struct pimpl_allocator_type;

    object_member(deep::json::string &&name, deep::json::value &&v);
    object_member(const deep::json::string &name, deep::json::value &&v);
    object_member(deep::json::string &&name, const deep::json::value &v);
    object_member(const deep::json::string &name, const deep::json::value &v);
    object_member(object_member &&other) noexcept;
    object_member(const object_member &other);
    ~object_member();

    const deep::json::string &get_name() const noexcept;

    deep::json::value &get_value() & noexcept;
    deep::json::value &&get_value() && noexcept;
    const deep::json::value &get_value() const & noexcept;
    const deep::json::value &&get_value() const && noexcept;

    void set_value(deep::json::value &&v);
    void set_value(const deep::json::value &v);

    object_member &operator=(object_member &&other) noexcept;
    object_member &operator=(const object_member &other);

private:
    struct {
        alignas(void *) unsigned char data_[sizeof(void *) * 2];
    } storage_;
};

class object;

template <typename T>
std::enable_if_t<deep::json::detail::is_std_container_compatible_with_object<T>::value, deep::json::object> make_json_object(T &&t);

namespace detail {

template <typename T, typename... Args>
struct is_object_compatible_impl : std::false_type {};

template <typename... Args>
struct is_object_compatible_impl<deep::core::void_t<decltype(make_json_object(std::declval<Args &&>()...))>, Args...>
    : std::true_type
{
};

template <typename... Args>
struct is_object_compatible : deep::json::detail::is_object_compatible_impl<deep::core::void_t<>, Args...>
{
};

} /* detail */

class DEEPBASE_JSON_VISIBILITY_CLASS object
{
public:
    struct pimpl_allocator_type;
    class range_iterator;
    class range_const_iterator;

    object() noexcept;
    object(std::initializer_list<deep::json::object_member> ilist);
    object(object &&other) noexcept;
    object(const object &other);
    ~object();

    template <typename... Args, std::enable_if_t<deep::json::detail::is_object_compatible<Args &&...>::value, int> = 0>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE object(Args &&... a)
        : object()
    {
        *this = make_json_object(std::forward<Args>(a)...);
    }

    void swap(object &other) noexcept;
    void clear() noexcept;

    bool is_empty() const noexcept;
    std::size_t get_size() const noexcept;
    bool contains(const deep::json::string &name) const;

    deep::json::value get_value(const deep::json::string &name) const;
    void set_value(deep::json::string &&name, deep::json::value &&v);
    void set_value(deep::json::string &&name, const deep::json::value &v);
    void set_value(const deep::json::string &name, deep::json::value &&v);
    void set_value(const deep::json::string &name, const deep::json::value &v);

    object &operator=(object &&other) noexcept;
    object &operator=(const object &other);
    deep::json::value &operator[](deep::json::string &&name) &;
    deep::json::value &operator[](const deep::json::string &name) &;
    deep::json::value &&operator[](deep::json::string &&name) &&;
    deep::json::value &&operator[](const deep::json::string &name) &&;

    template <typename T>
    DEEPBASE_JSON_VISIBILITY_METHODTEMPLATE std::enable_if_t<deep::json::detail::is_object_compatible<T>::value, object &> operator=(T &&t)
    {
        *this = make_json_object(std::forward<T>(t));
        return *this;
    }

private:
    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline void swap(deep::json::object &a, deep::json::object &b) noexcept {
        a.swap(b);
    }

    DEEPBASE_JSON_VISIBILITY_FUNCTION friend deep::json::object::range_iterator begin(deep::json::object &o) noexcept;
    DEEPBASE_JSON_VISIBILITY_FUNCTION friend deep::json::object::range_iterator end(deep::json::object &o) noexcept;
    DEEPBASE_JSON_VISIBILITY_FUNCTION friend deep::json::object::range_const_iterator begin(const deep::json::object &o) noexcept;
    DEEPBASE_JSON_VISIBILITY_FUNCTION friend deep::json::object::range_const_iterator end(const deep::json::object &o) noexcept;

    deep::core::pimpl::storage<object> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS object::range_iterator
{
public:
    struct pimpl_allocator_type;

    range_iterator() noexcept;
    range_iterator(range_iterator &&other) noexcept;
    range_iterator(const range_iterator &other);
    ~range_iterator();

    void swap(range_iterator &other) noexcept;

    deep::json::object_member &operator*();
    const deep::json::object_member &operator*() const;
    range_iterator &operator++();
    bool operator==(const range_iterator &other) const noexcept;
    bool operator==(const deep::json::object::range_const_iterator &other) const noexcept;
    bool operator!=(const range_iterator &other) const noexcept;
    bool operator!=(const deep::json::object::range_const_iterator &other) const noexcept;
    range_iterator &operator=(range_iterator &&other) noexcept;
    range_iterator &operator=(const range_iterator &other);

private:
    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline void swap(deep::json::object::range_iterator &a, deep::json::object::range_iterator &b) noexcept {
        a.swap(b);
    }

    deep::core::pimpl::storage<range_iterator> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS object::range_const_iterator
{
public:
    struct pimpl_allocator_type;

    range_const_iterator() noexcept;
    range_const_iterator(range_const_iterator &&other) noexcept;
    range_const_iterator(const range_const_iterator &other);
    range_const_iterator(const deep::json::object::range_iterator &other);
    ~range_const_iterator();

    void swap(range_const_iterator &other) noexcept;

    const deep::json::object_member &operator*() const;
    range_const_iterator &operator++();
    bool operator==(const range_const_iterator &other) const noexcept;
    bool operator==(const deep::json::object::range_iterator &other) const noexcept;
    bool operator!=(const range_const_iterator &other) const noexcept;
    bool operator!=(const deep::json::object::range_iterator &other) const noexcept;
    range_const_iterator &operator=(range_const_iterator &&other) noexcept;
    range_const_iterator &operator=(const range_const_iterator &other);

private:
    DEEPBASE_JSON_VISIBILITY_HIDDEN friend inline void swap(deep::json::object::range_const_iterator &a, deep::json::object::range_const_iterator &b) noexcept {
        a.swap(b);
    }

    deep::core::pimpl::storage<range_const_iterator> impl_;
};

template <typename T>
DEEPBASE_JSON_VISIBILITY_FUNCTIONTEMPLATE std::enable_if_t<
                                              deep::json::detail::is_std_container_compatible_with_object<T>::value,
                                              deep::json::object
                                          > make_json_object(T &&t)
{
    deep::json::object o;

    for(auto &&x : std::forward<T>(t)) {
        o.set_value(std::forward<deep::core::copy_cvref_t<decltype(x.first), T &&>>(x.first),
                    std::forward<deep::core::copy_cvref_t<decltype(x.second), T &&>>(x.second));
    }

    return o;
}

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_OBJECT_HPP_INCLUDED */
