#ifndef DEEP_CORE_RESULT_ARGUMENT_HPP_INCLUDED
#define DEEP_CORE_RESULT_ARGUMENT_HPP_INCLUDED

#include "deep/core/config.hpp"

#include <utility>
#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result {

class DEEPBASE_CORE_VISIBILITY_CLASS argument
{
public:
    argument(argument &&) = delete;
    argument(const argument &) = delete;

    const char *get_name() const noexcept;
    const char *get_value() const noexcept;

    argument &operator=(argument &&) = delete;
    argument &operator=(const argument &) = delete;

protected:
    argument() = default;
    ~argument() = default;
};

class DEEPBASE_CORE_VISIBILITY_CLASS argument_list
{
public:
    class iterator;
    class const_iterator;

    argument_list();
    argument_list(argument_list &&other);
    argument_list(const argument_list &) = delete;
    ~argument_list();

    iterator begin() noexcept;
    const_iterator begin() const noexcept;
    const_iterator cbegin() const noexcept;

    iterator end() noexcept;
    const_iterator end() const noexcept;
    const_iterator cend() const noexcept;

    void swap(argument_list &other) noexcept;

    void set_argument(const std::string &name, const std::string &value);

    argument_list &operator=(argument_list &&other);
    argument_list &operator=(const argument_list &) = delete;

private:
    std::aligned_storage_t<sizeof(void *) * 2, alignof(void *)> impl_;
};

class DEEPBASE_CORE_VISIBILITY_CLASS argument_list::iterator
{
public:
    using difference_type   = std::ptrdiff_t;
    using value_type        = deep::core::result::argument;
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
    friend deep::core::result::argument_list;

    explicit iterator(deep::core::result::argument *arg) noexcept;

    deep::core::result::argument *argument_;
};

class DEEPBASE_CORE_VISIBILITY_CLASS argument_list::const_iterator
{
public:
    using difference_type   = std::ptrdiff_t;
    using value_type        = deep::core::result::argument;
    using pointer           = const value_type *;
    using reference         = const value_type &;
    using iterator_category = std::forward_iterator_tag;

    const_iterator() noexcept;
    const_iterator(const deep::core::result::argument_list::iterator &other) noexcept;
    const_iterator(const_iterator &&other) noexcept;
    const_iterator(const const_iterator &other) noexcept;
    ~const_iterator();

    void swap(const_iterator &other) noexcept;

    reference operator*() const;
    pointer operator->() const;
    const_iterator &operator++();
    const_iterator operator++(int);
    const_iterator &operator=(const deep::core::result::argument_list::iterator &other) noexcept;
    const_iterator &operator=(const_iterator &&other) noexcept;
    const_iterator &operator=(const const_iterator &other) noexcept;
    bool operator==(const const_iterator &other) const noexcept;
    bool operator!=(const const_iterator &other) const noexcept;

private:
    friend deep::core::result::argument_list;

    explicit const_iterator(const deep::core::result::argument *arg) noexcept;

    const deep::core::result::argument *argument_;
};

} /* result */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace std {

static inline void swap(deep::core::result::argument_list &a, deep::core::result::argument_list &b) noexcept {
    a.swap(b);
}

static inline void swap(deep::core::result::argument_list::iterator &a, deep::core::result::argument_list::iterator &b) noexcept {
    a.swap(b);
}

static inline void swap(deep::core::result::argument_list::const_iterator &a, deep::core::result::argument_list::const_iterator &b) noexcept {
    a.swap(b);
}

} /* std */

#endif /* DEEP_CORE_RESULT_ARGUMENT_HPP_INCLUDED */
