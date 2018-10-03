#ifndef DEEP_JSON_OBJECT_HPP_INCLUDED
#define DEEP_JSON_OBJECT_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/json/member.hpp"

#include "deep/core/double_linked_list.hpp"
#include "deep/core/pimpl.hpp"

#include <string>
#include <map>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_JSON_VISIBILITY_CLASS object_iterator
{
public:
    object_iterator() noexcept;
    object_iterator(object_iterator &&other) noexcept;
    object_iterator(const object_iterator &other) noexcept;
    ~object_iterator() noexcept;

    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = deep::json::member;
    using const_pointer = const value_type *;
    using pointer = value_type *;
    using const_reference = const value_type &;
    using reference = value_type &;

    object_iterator &operator++();
    object_iterator &operator--();
    object_iterator operator++(int);
    object_iterator operator--(int);

    bool operator==(const object_iterator &other);
    bool operator!=(const object_iterator &other);

    const_reference operator*() const;
    reference operator*();
    const_pointer operator->() const;
    pointer operator->();

    object_iterator& operator=(const object_iterator &other);
    object_iterator& operator=(object_iterator &&other);

private:
    struct data;
    friend class object;

    explicit object_iterator(data &&obj) noexcept;

    deep::core::pimpl::container<data> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS object_const_iterator
{
public:
    object_const_iterator() noexcept;
    object_const_iterator(object_const_iterator &&other) noexcept;
    object_const_iterator(const object_const_iterator &other) noexcept;
    ~object_const_iterator() noexcept;

    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = deep::json::member;
    using pointer = const value_type *;
    using const_pointer = const value_type *;
    using reference = const value_type &;
    using const_reference = const value_type &;

    object_const_iterator &operator++();
    object_const_iterator &operator--();
    object_const_iterator operator++(int);
    object_const_iterator operator--(int);

    bool operator==(const object_const_iterator &other);
    bool operator!=(const object_const_iterator &other);

    reference operator*() const;
    pointer operator->() const;

    object_const_iterator& operator=(const object_const_iterator &other);
    object_const_iterator& operator=(object_const_iterator &&other);

private:
    struct data;
    friend class object;

    explicit object_const_iterator(data &&obj) noexcept;

    deep::core::pimpl::container<data> impl_;
};

class DEEPBASE_JSON_VISIBILITY_CLASS object
{
public:
    using const_iterator = deep::json::object_const_iterator;
    using iterator = deep::json::object_iterator;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_pointer = const deep::json::member *;
    using pointer = deep::json::member *;
    using const_reference = const deep::json::member &;
    using reference = deep::json::member &;

    object();
    object(object &&other);
    object(const object &other);
    ~object();

    void swap(object &other) noexcept;

    bool empty() const;
    std::size_t size() const;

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

    void add(const deep::json::member &memb);

    bool has_member(const std::string &name) const;
    bool has_member(const char* name) const;

    iterator find(const std::string &name);
    iterator find(const char* name);

    const_iterator find(const std::string &name) const;
    const_iterator find(const char* name) const;

    reference at(const std::string &value);
    const_reference at(const std::string &value) const;

    reference operator[](const std::string &value);

    object& operator=(const object &other);
    object& operator=(object &&other);

private:
    struct data;
    deep::core::pimpl::container<data> impl_;

    friend iterator;
    friend const_iterator;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_OBJECT_HPP_INCLUDED */
