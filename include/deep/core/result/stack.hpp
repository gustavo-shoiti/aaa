#ifndef DEEP_CORE_RESULT_STACK_HPP_INCLUDED
#define DEEP_CORE_RESULT_STACK_HPP_INCLUDED

#include "deep/core/config.hpp"
#include "deep/core/result/category.hpp"
#include "deep/core/result/code.hpp"
#include "deep/core/result/argument.hpp"

#include <utility>
#include <string>
#include <iterator>
#include <type_traits>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result {

class DEEPBASE_CORE_VISIBILITY_CLASS stack
{
public:
    class item;

    using value_type      = stack::item;
    using reference       = value_type &;
    using const_reference = const value_type &;
    using pointer         = value_type *;
    using const_pointer   = const value_type *;
    class iterator;
    class const_iterator;

    stack() noexcept;
    stack(stack &&other);
    stack(const stack &other);
    ~stack();

    template <typename Category, int Value, typename... Args>
    stack(deep::core::result::code<Category, Value> code, Args &&... a)
        : stack()
    {
        this->push(code, std::forward<Args>(a)...);
    }

    iterator begin() noexcept;
    const_iterator begin() const noexcept;
    const_iterator cbegin() const noexcept;

    iterator end() noexcept;
    const_iterator end() const noexcept;
    const_iterator cend() const noexcept;

    void reset() noexcept;
    void swap(stack &other) noexcept;

    int get_value() const noexcept;
    bool has_failed() const noexcept;
    bool has_succedded() const noexcept;
    deep::core::result::severity get_severity() const noexcept;
    const char *get_message() const noexcept;
    const deep::core::result::category &get_category() const noexcept;

    deep::core::result::argument_list &get_argument_range() noexcept;
    const deep::core::result::argument_list &get_argument_range() const noexcept;

    template <typename Category, int Value, typename... Args>
    void push(deep::core::result::code<Category, Value> code, Args &&... a) {
        auto &new_item = this->push_item(code.get_category(), code.get_value());

        code.get_category().create(new_item, code, std::forward<Args>(a)...);
    }

    template <typename Category, int Value, typename... Args>
    void assign(deep::core::result::code<Category, Value> code, Args &&... a) {
        deep::core::result::stack new_rs;
        new_rs.push(code, std::forward<Args>(a)...);
        *this = std::move(new_rs);
    }

    stack &operator=(stack &&other) noexcept;
    stack &operator=(const stack &other);
    bool operator==(const stack &other) const noexcept;
    bool operator!=(const stack &other) const noexcept;

private:
    stack::item &push_item(const deep::core::result::category &cat, int value);

    std::aligned_storage<sizeof(void *) * 2, alignof(void *)>::type impl_;
};

template <typename Category, int Value>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline bool operator==(const deep::core::result::stack &rs, deep::core::result::code<Category, Value> sc) noexcept
{
    return rs.get_value() == sc.get_value() && rs.get_category() == sc.get_category();
}

template <typename Category, int Value>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline bool operator==(deep::core::result::code<Category, Value> sc, const deep::core::result::stack &rs) noexcept
{
    return rs == sc;
}

template <typename Category, int Value>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline bool operator!=(const deep::core::result::stack &rs, deep::core::result::code<Category, Value> sc) noexcept
{
    return !(rs == sc);
}

template <typename Category, int Value>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline bool operator!=(deep::core::result::code<Category, Value> sc, const deep::core::result::stack &rs) noexcept
{
    return !(sc == rs);
}

class DEEPBASE_CORE_VISIBILITY_CLASS stack::item
{
public:
    item(item &&) = delete;
    item(const item &) = delete;

    int get_value() const noexcept;
    bool has_succedded() const noexcept;
    bool has_failed() const noexcept;
    const char *get_message() const noexcept;
    const deep::core::result::category &get_category() const noexcept;

    void set_severity(deep::core::result::severity severity) noexcept;
    deep::core::result::severity get_severity() const noexcept;

    void set_argument(const std::string &name, const std::string &value);
    const char *get_argument_value(const std::string &name) const;

    deep::core::result::argument_list &get_argument_range() noexcept;
    const deep::core::result::argument_list &get_argument_range() const noexcept;

    item &operator=(item &&) = delete;
    item &operator=(const item &) = delete;
    bool operator==(const item &other) const noexcept;
    bool operator!=(const item &other) const noexcept;

protected:
    item();
    ~item();
};

class DEEPBASE_CORE_VISIBILITY_CLASS stack::iterator
{
public:
    using difference_type   = std::ptrdiff_t;
    using value_type        = deep::core::result::stack::item;
    using pointer           = value_type *;
    using reference         = value_type &;
    using iterator_category = std::forward_iterator_tag;

    iterator() noexcept;
    iterator(iterator &&other) noexcept;
    iterator(const iterator &other) noexcept;
    ~iterator();

    void swap(iterator &other) noexcept;

    reference operator*() const;
    pointer operator->() const;
    iterator &operator++();
    iterator operator++(int);
    iterator &operator=(iterator &&other) noexcept;
    iterator &operator=(const iterator &other) noexcept;
    bool operator==(const iterator &other) const noexcept;
    bool operator!=(const iterator &other) const noexcept;

private:
    friend deep::core::result::stack;

    explicit iterator(deep::core::result::stack::item *p) noexcept;

    deep::core::result::stack::item *item_;
};

class DEEPBASE_CORE_VISIBILITY_CLASS stack::const_iterator
{
public:
    using difference_type   = std::ptrdiff_t;
    using value_type        = deep::core::result::stack::item;
    using pointer           = const value_type *;
    using reference         = const value_type &;
    using iterator_category = std::forward_iterator_tag;

    const_iterator() noexcept;
    const_iterator(const iterator &other) noexcept;
    const_iterator(const_iterator &&other) noexcept;
    const_iterator(const const_iterator &other) noexcept;
    ~const_iterator();

    void swap(const_iterator &other) noexcept;

    reference operator*() const;
    pointer operator->() const;
    const_iterator &operator++();
    const_iterator operator++(int);
    const_iterator &operator=(const iterator &other) noexcept;
    const_iterator &operator=(const_iterator &&other) noexcept;
    const_iterator &operator=(const const_iterator &other) noexcept;
    bool operator==(const const_iterator &other) const noexcept;
    bool operator!=(const const_iterator &other) const noexcept;

private:
    friend deep::core::result::stack;

    explicit const_iterator(const deep::core::result::stack::item *p) noexcept;

    const deep::core::result::stack::item *item_;
};

template <typename Category, int Value>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline bool operator==(const deep::core::result::stack::item &i, deep::core::result::code<Category, Value> sc) noexcept
{
    return i.get_value() == sc.get_value() && i.get_category() == sc.get_category();
}

template <typename Category, int Value>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline bool operator==(deep::core::result::code<Category, Value> sc, const deep::core::result::stack::item &i) noexcept
{
    return i == sc;
}

template <typename Category, int Value>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline bool operator!=(const deep::core::result::stack::item &i, deep::core::result::code<Category, Value> sc) noexcept
{
    return !(i == sc);
}

template <typename Category, int Value>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE inline bool operator!=(deep::core::result::code<Category, Value> sc, const deep::core::result::stack::item &i) noexcept
{
    return !(sc == i);
}

} /* result */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace std {

static inline void swap(deep::core::result::stack &a, deep::core::result::stack &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

static inline void swap(deep::core::result::stack::iterator &a, deep::core::result::stack::iterator &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

static inline void swap(deep::core::result::stack::const_iterator &a, deep::core::result::stack::const_iterator &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

} /* std */

#endif /* DEEP_CORE_RESULT_STACK_HPP_INCLUDED */
