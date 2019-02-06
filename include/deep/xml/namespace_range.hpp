#ifndef DEEP_XML_NAMESPACERANGE_HPP_INCLUDED
#define DEEP_XML_NAMESPACERANGE_HPP_INCLUDED

#include "deep/xml/config.hpp"
#include "deep/xml/namespace_id.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/result/stack.hpp"
#include "deep/core/double_linked_list.hpp"

#include <utility>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct element_data;

} /* detail */

class const_namespace_range;

class DEEPBASE_XML_VISIBILITY_CLASS mutable_namespace_range
{
    using list_type = deep::core::double_linked_list<deep::xml::namespace_id>;

public:
    using value_type             = list_type::value_type;
    using size_type              = list_type::size_type;
    using difference_type        = list_type::difference_type;
    using reference              = list_type::reference;
    using const_reference        = list_type::const_reference;
    using pointer                = list_type::pointer;
    using const_pointer          = list_type::const_pointer;
    using iterator               = list_type::iterator;
    using const_iterator         = list_type::const_iterator;
    using reverse_iterator       = list_type::reverse_iterator;
    using const_reverse_iterator = list_type::const_reverse_iterator;

    explicit mutable_namespace_range(deep::xml::detail::element_data &data) noexcept;
    mutable_namespace_range(mutable_namespace_range &&other) noexcept;
    mutable_namespace_range(const mutable_namespace_range &other) noexcept;
    ~mutable_namespace_range();

    void swap(mutable_namespace_range &other) noexcept;
    pointer append(const deep::xml::namespace_id &ns, deep::core::result::stack &rs);
    pointer prepend(const deep::xml::namespace_id &ns, deep::core::result::stack &rs);
    iterator insert(const_iterator pos, const deep::xml::namespace_id &ns, deep::core::result::stack &rs);
    iterator erase(const_iterator pos, deep::core::result::stack &rs);
    void remove(const std::string &prefix, deep::core::result::stack &rs);

    /* std iterators support */
    std::size_t size() const noexcept;

    reference front();
    const_reference front() const;

    reference back();
    const_reference back() const;

    iterator begin() noexcept;
    const_iterator begin() const noexcept;
    const_iterator cbegin() const noexcept;

    reverse_iterator rbegin() noexcept;
    const_reverse_iterator rbegin() const noexcept;
    const_reverse_iterator crbegin() const noexcept;

    iterator end() noexcept;
    const_iterator end() const noexcept;
    const_iterator cend() const noexcept;

    reverse_iterator rend() noexcept;
    const_reverse_iterator rend() const noexcept;
    const_reverse_iterator crend() const noexcept;

    iterator find(const std::string &prefix);
    const_iterator find(const std::string &prefix) const;

    mutable_namespace_range &operator=(mutable_namespace_range &&other) noexcept;
    mutable_namespace_range &operator=(const mutable_namespace_range &other) noexcept;

private:
    friend deep::xml::const_namespace_range;

    struct data;

    deep::core::pimpl::container<data> impl_;
};

class DEEPBASE_XML_VISIBILITY_CLASS const_namespace_range
{
    using list_type = deep::core::double_linked_list<deep::xml::namespace_id>;

public:
    using value_type             = list_type::value_type;
    using size_type              = list_type::size_type;
    using difference_type        = list_type::difference_type;
    using reference              = list_type::reference;
    using const_reference        = list_type::const_reference;
    using pointer                = list_type::pointer;
    using const_pointer          = list_type::const_pointer;
    using iterator               = list_type::iterator;
    using const_iterator         = list_type::const_iterator;
    using reverse_iterator       = list_type::reverse_iterator;
    using const_reverse_iterator = list_type::const_reverse_iterator;

    explicit const_namespace_range(const deep::xml::detail::element_data &data) noexcept;
    const_namespace_range(const_namespace_range &&other) noexcept;
    const_namespace_range(const const_namespace_range &other) noexcept;
    const_namespace_range(const deep::xml::mutable_namespace_range &other) noexcept;
    ~const_namespace_range();

    void swap(const_namespace_range &other) noexcept;

    /* std iterators support */
    std::size_t size() const noexcept;

    const_reference front() const;
    const_reference back() const;

    const_iterator begin() const noexcept;
    const_iterator cbegin() const noexcept;

    const_reverse_iterator rbegin() const noexcept;
    const_reverse_iterator crbegin() const noexcept;

    const_iterator end() const noexcept;
    const_iterator cend() const noexcept;

    const_reverse_iterator rend() const noexcept;
    const_reverse_iterator crend() const noexcept;

    const_iterator find(const std::string &prefix) const;

    const_namespace_range &operator=(const_namespace_range &&other) noexcept;
    const_namespace_range &operator=(const const_namespace_range &other) noexcept;
    const_namespace_range &operator=(const deep::xml::mutable_namespace_range &other) noexcept;

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

namespace std {

DEEPBASE_XML_VISIBILITY_HIDDEN inline void swap(deep::xml::mutable_namespace_range &a, deep::xml::mutable_namespace_range &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

DEEPBASE_XML_VISIBILITY_HIDDEN inline void swap(deep::xml::const_namespace_range &a, deep::xml::const_namespace_range &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

} /* std */

#endif /* DEEP_XML_NAMESPACERANGE_HPP_INCLUDED */
