#ifndef DEEP_JSON_ARRAY_HPP_INCLUDED
#define DEEP_JSON_ARRAY_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl_ptr.hpp"
#include "deep/core/utility.hpp"

#include <iterator>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

class array_impl;

} /* detail */

class value;
class array;

class DEEPBASE_JSON_VISIBILITY_CLASS array_iterator
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = deep::json::value;
    using const_pointer = const value_type *;
    using pointer = value_type *;
    using const_reference = const value_type &;
    using reference = value_type &;

    array_iterator() noexcept;
    array_iterator(array_iterator &&other) noexcept;
    array_iterator(const array_iterator &other) noexcept;
    ~array_iterator() noexcept;

    const_reference operator*() const;
    reference operator*();
    const_pointer operator->() const;
    pointer operator->();
    array_iterator &operator++();
    array_iterator &operator--();
    array_iterator operator++(int);
    array_iterator operator--(int);
    bool operator==(const array_iterator &other) const noexcept;
    bool operator!=(const array_iterator &other) const noexcept;
    array_iterator &operator=(array_iterator &&other) noexcept;
    array_iterator &operator=(const array_iterator &other) noexcept;

private:
    friend deep::json::array;

    struct impl;

    deep::core::pimpl_iterator_data<impl> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS array_const_iterator
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = deep::json::value;
    using const_pointer = const value_type *;
    using pointer = const value_type *;
    using const_reference = const value_type &;
    using reference = const value_type &;

    array_const_iterator() noexcept;
    array_const_iterator(array_const_iterator &&other) noexcept;
    array_const_iterator(const array_const_iterator &other) noexcept;
    array_const_iterator(const deep::json::array_iterator &other) noexcept;
    ~array_const_iterator() noexcept;

    const_reference operator*() const;
    const_pointer operator->() const;
    array_const_iterator &operator++();
    array_const_iterator &operator--();
    array_const_iterator operator++(int);
    array_const_iterator operator--(int);
    bool operator==(const array_const_iterator &other) const noexcept;
    bool operator!=(const array_const_iterator &other) const noexcept;
    array_const_iterator &operator=(array_const_iterator &&other) noexcept;
    array_const_iterator &operator=(const array_const_iterator &other) noexcept;
    array_const_iterator &operator=(const deep::json::array_iterator &other) noexcept;

private:
    friend deep::json::array;

    struct impl;

    deep::core::pimpl_iterator_data<impl> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS array
{
public:
    using const_iterator = deep::json::array_const_iterator;
    using iterator = deep::json::array_iterator;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_pointer = const deep::json::value *;
    using pointer = deep::json::value *;
    using const_reference = const deep::json::value &;
    using reference = deep::json::value &;

    array() noexcept;
    array(array &&other) noexcept;
    array(const array &other);
    ~array();

    void swap(array &other) noexcept;

    bool empty() const noexcept;
    std::size_t size() const noexcept;

    iterator begin() noexcept;
    const_iterator begin() const noexcept;
    const_iterator cbegin() const noexcept;

    iterator end() noexcept;
    const_iterator end() const noexcept;
    const_iterator cend() const noexcept;

    reverse_iterator rbegin() noexcept;
    const_reverse_iterator rbegin() const noexcept;
    const_reverse_iterator crbegin() const noexcept;

    reverse_iterator rend() noexcept;
    const_reverse_iterator rend() const noexcept;
    const_reverse_iterator crend() const noexcept;

    void push_back(deep::json::value &&val);
    void push_back(const deep::json::value &val);

    deep::json::value &operator[](std::size_t index);
    const deep::json::value &operator[](std::size_t index) const;

    array &operator=(array &&other) noexcept;
    array &operator=(const array &other);

private:
    friend deep::json::value;

    deep::core::pimpl_ptr<deep::json::detail::array_impl> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

namespace std {

inline void swap(deep::json::array &a, deep::json::array &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_JSON_ARRAY_HPP_INCLUDED */
