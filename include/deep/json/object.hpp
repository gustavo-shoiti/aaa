#ifndef DEEP_JSON_OBJECT_HPP_INCLUDED
#define DEEP_JSON_OBJECT_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/json/value.hpp"

#include "deep/core/string_view.hpp"
#include "deep/core/utility.hpp"

#include <string>
#include <initializer_list>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class object_impl;

} /* detail */

class DEEPBASE_JSON_VISIBILITY_CLASS object
{
public:
    class member;
    using value_type             = object::member;
    using reference              = object::value_type &;
    using const_reference        = const object::value_type &;
    using pointer                = object::value_type *;
    using const_pointer          = const object::value_type *;
    class iterator;
    class const_iterator;
    using reverse_iterator       = std::reverse_iterator<object::iterator>;
    using const_reverse_iterator = std::reverse_iterator<object::const_iterator>;

    object() noexcept;
    object(object &&other) noexcept;
    object(const object &other);
    object(std::initializer_list<object::value_type> il);
    ~object();

    object::iterator begin() noexcept;
    object::const_iterator begin() const noexcept;
    object::const_iterator cbegin() const noexcept;

    object::iterator end() noexcept;
    object::const_iterator end() const noexcept;
    object::const_iterator cend() const noexcept;

    object::reverse_iterator rbegin() noexcept;
    object::const_reverse_iterator rbegin() const noexcept;
    object::const_reverse_iterator crbegin() const noexcept;

    object::reverse_iterator rend() noexcept;
    object::const_reverse_iterator rend() const noexcept;
    object::const_reverse_iterator crend() const noexcept;

    void swap(object &other) noexcept;

    deep::json::value &at(deep::core::string_view name);
    const deep::json::value &at(deep::core::string_view name) const;

    object::iterator find(deep::core::string_view name);
    object::const_iterator find(deep::core::string_view name) const;

    bool empty() const noexcept;
    bool contains(deep::core::string_view name) const;
    std::size_t size() const noexcept;

    void clear();

    //std::pair<object::iterator, bool> insert(object::const_iterator pos, const object::value_type &v);
    //std::pair<object::iterator, bool> insert(object::const_iterator pos, std::initializer_list<object::value_type> il);

    //template <typename... Args>
    //std::pair<object::iterator, bool> emplace(Args &&... a);

    void append(const object::value_type &v);
    void append(deep::core::string_view name, deep::json::value &&val);
    void append(deep::core::string_view name, const deep::json::value &val);

    void erase(deep::core::string_view name);
    //object::iterator erase(object::const_iterator pos);
    //object::iterator erase(object::const_iterator first, object::const_iterator last);

    object &operator=(object &&other) noexcept;
    object &operator=(const object &other);
    object &operator=(std::initializer_list<object::value_type> il);
    deep::json::value &operator[](deep::core::string_view str);

private:
    friend deep::json::value;

    deep::core::pimpl_ptr<deep::json::detail::object_impl> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS deep::json::object::member
{
public:
    explicit member(deep::core::string_view name);
    member(deep::core::string_view name, deep::json::value &&val);
    member(deep::core::string_view name, const deep::json::value &val);
    member(const member &other);
    ~member();

    std::string get_name() const;

    deep::json::value get_value() const;
    void set_value(deep::json::value &&val);
    void set_value(const deep::json::value &val);

    member &operator=(const member &other) = delete;

private:
    friend deep::json::object;

    struct impl;

    deep::core::pimpl_ptr<impl> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS deep::json::object::iterator
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type   = std::ptrdiff_t;
    using value_type        = deep::json::object::member;
    using const_pointer     = const value_type *;
    using pointer           = value_type *;
    using const_reference   = const value_type &;
    using reference         = value_type &;

    iterator() noexcept;
    iterator(iterator &&other) noexcept;
    iterator(const iterator &other) noexcept;
    ~iterator() noexcept;

    const_reference operator*() const;
    reference operator*();
    const_pointer operator->() const;
    pointer operator->();
    iterator &operator++();
    iterator &operator--();
    iterator operator++(int);
    iterator operator--(int);
    bool operator==(const iterator &other) const noexcept;
    bool operator!=(const iterator &other) const noexcept;
    iterator &operator=(iterator &&other) noexcept;
    iterator &operator=(const iterator &other) noexcept;

private:
    friend deep::json::object;

    struct impl;

    deep::core::pimpl_iterator_data<impl> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS deep::json::object::const_iterator
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = deep::json::object::member;
    using const_pointer = const value_type *;
    using pointer = const value_type *;
    using const_reference = const value_type &;
    using reference = const value_type &;

    const_iterator() noexcept;
    const_iterator(const_iterator &&other) noexcept;
    const_iterator(const const_iterator &other) noexcept;
    const_iterator(const deep::json::object::iterator &other) noexcept;
    ~const_iterator() noexcept;

    const_reference operator*() const;
    const_pointer operator->() const;
    const_iterator &operator++();
    const_iterator &operator--();
    const_iterator operator++(int);
    const_iterator operator--(int);
    bool operator==(const const_iterator &other) const noexcept;
    bool operator!=(const const_iterator &other) const noexcept;
    const_iterator &operator=(const_iterator &&other) noexcept;
    const_iterator &operator=(const const_iterator &other) noexcept;
    const_iterator &operator=(const deep::json::object::iterator &other) noexcept;

private:
    friend deep::json::object;

    struct impl;

    deep::core::pimpl_iterator_data<impl> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

namespace std {

inline void swap(deep::json::object &a, deep::json::object &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_JSON_OBJECT_HPP_INCLUDED */
