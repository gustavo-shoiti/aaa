#ifndef DEEP_JSON_ARRAY_HPP_INCLUDED
#define DEEP_JSON_ARRAY_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class value;

class DEEPBASE_JSON_VISIBILITY_CLASS array_iterator
{
public:
    array_iterator() /*noexcept*/;
    array_iterator(array_iterator &&other) noexcept;
    array_iterator(const array_iterator &other) noexcept;
    ~array_iterator() noexcept;

    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = deep::json::value;
    using const_pointer = const value_type *;
    using pointer = value_type *;
    using const_reference = const value_type &;
    using reference = value_type &;

    array_iterator &operator++();
    array_iterator &operator--();
    array_iterator operator++(int);
    array_iterator operator--(int);

    array_iterator operator+(std::size_t n);
    array_iterator operator-(std::size_t n);
    array_iterator &operator+=(std::size_t n);
    array_iterator &operator-=(std::size_t n);

    bool operator==(const array_iterator &other);
    bool operator!=(const array_iterator &other);

    const_reference operator*() const;
    reference operator*();
    const_pointer operator->() const;
    pointer operator->();

    array_iterator &operator=(const array_iterator &other) noexcept;
    array_iterator &operator=(array_iterator &&other) noexcept;

private:
    struct data;
    friend class array;

    explicit array_iterator(data &&value) noexcept;

    deep::core::pimpl::container<data> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS array_const_iterator
{
public:
    array_const_iterator() /*noexcept*/;
    array_const_iterator(array_const_iterator &&other) noexcept;
    array_const_iterator(const array_const_iterator &other) noexcept;
    ~array_const_iterator() noexcept;

    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = deep::json::value;
    using pointer = const value_type *;
    using const_pointer = const value_type *;
    using reference = const value_type &;
    using const_reference = const value_type &;

    array_const_iterator &operator++();
    array_const_iterator &operator--();
    array_const_iterator operator++(int);
    array_const_iterator operator--(int);

    array_const_iterator operator+(std::size_t n);
    array_const_iterator operator-(std::size_t n);
    array_const_iterator &operator+=(std::size_t n);
    array_const_iterator &operator-=(std::size_t n);

    bool operator==(const array_const_iterator &other);
    bool operator!=(const array_const_iterator &other);

    reference operator*() const;
    pointer operator->() const;

    array_const_iterator &operator=(const array_const_iterator &other) noexcept;
    array_const_iterator &operator=(array_const_iterator &&other) noexcept;

private:
    struct data;
    friend class array;

    explicit array_const_iterator(data &&obj) noexcept;

    deep::core::pimpl::container<data> impl_;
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

    array();
    array(array &&other);
    array(const array &other);
    ~array();

    void swap(array &other) noexcept;

    std::size_t size() const;
    bool empty() const;

    iterator begin() noexcept;
    iterator end() noexcept;

    const_iterator begin() const noexcept;
    const_iterator end() const noexcept;

    const_iterator cbegin() const noexcept;
    const_iterator cend() const noexcept;

    reverse_iterator rbegin() noexcept;
    reverse_iterator rend() noexcept;

    const_reverse_iterator rbegin() const noexcept;
    const_reverse_iterator rend() const noexcept;

    const_reverse_iterator crbegin() const noexcept;
    const_reverse_iterator crend() const noexcept;

    void push_back(const deep::json::value &val);

    iterator erase(iterator pos);
    const_iterator erase(const_iterator pos);

    iterator erase(iterator begin_pos, iterator end_pos);
    const_iterator erase(const_iterator begin_pos, const_iterator end_pos);

    const deep::json::value& operator[](std::size_t value) const;
    deep::json::value& operator[](std::size_t value);

    array &operator=(const array &other);
    array &operator=(array &&other) noexcept;

private:
    struct data;
    deep::core::pimpl::container<data, sizeof(void *) * 3> impl_;
    friend iterator;
    friend const_iterator;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_ARRAY_HPP_INCLUDED */
