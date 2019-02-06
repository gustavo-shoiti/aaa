#ifndef DEEP_XML_NODERANGE_HPP_INCLUDED
#define DEEP_XML_NODERANGE_HPP_INCLUDED

#include "deep/xml/config.hpp"
#include "deep/xml/node.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/double_linked_list.hpp"

#include <utility>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct element_data;

} /* detail */

class const_node_range;

class DEEPBASE_XML_VISIBILITY_CLASS mutable_node_range
{
    using list_type = deep::core::double_linked_list<deep::xml::node>;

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

    explicit mutable_node_range(deep::xml::detail::element_data &data) noexcept;
    mutable_node_range(mutable_node_range &&other) noexcept;
    mutable_node_range(const mutable_node_range &other) noexcept;
    ~mutable_node_range();

    void swap(mutable_node_range &other) noexcept;

    deep::xml::text *append(deep::xml::text &&t);
    deep::xml::text *append(const deep::xml::text &t);
    deep::xml::cdata_section *append(deep::xml::cdata_section &&cdata);
    deep::xml::cdata_section *append(const deep::xml::cdata_section &cdata);
    deep::xml::element *append(deep::xml::element &&e);
    deep::xml::element *append(const deep::xml::element &e);

    deep::xml::text *prepend(deep::xml::text &&t);
    deep::xml::text *prepend(const deep::xml::text &t);
    deep::xml::cdata_section *prepend(deep::xml::cdata_section &&cdata);
    deep::xml::cdata_section *prepend(const deep::xml::cdata_section &cdata);
    deep::xml::element *prepend(deep::xml::element &&e);
    deep::xml::element *prepend(const deep::xml::element &e);

    iterator insert(const_iterator pos, deep::xml::text &&t);
    iterator insert(const_iterator pos, const deep::xml::text &t);
    iterator insert(const_iterator pos, deep::xml::cdata_section &&cdata);
    iterator insert(const_iterator pos, const deep::xml::cdata_section &cdata);
    iterator insert(const_iterator pos, deep::xml::element &&e);
    iterator insert(const_iterator pos, const deep::xml::element &e);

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

    iterator erase(const_iterator pos);

    mutable_node_range &operator=(mutable_node_range &&other) noexcept;
    mutable_node_range &operator=(const mutable_node_range &other) noexcept;

private:
    friend deep::xml::const_node_range;

    struct data;

    deep::core::pimpl::container<data> impl_;
};

class DEEPBASE_XML_VISIBILITY_CLASS const_node_range
{
    using list_type = deep::core::double_linked_list<deep::xml::node>;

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

    explicit const_node_range(const deep::xml::detail::element_data &data) noexcept;
    const_node_range(const_node_range &&other) noexcept;
    const_node_range(const const_node_range &other) noexcept;
    const_node_range(const deep::xml::mutable_node_range &other) noexcept;
    ~const_node_range();

    void swap(const_node_range &other) noexcept;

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

    const_node_range &operator=(const_node_range &&other) noexcept;
    const_node_range &operator=(const const_node_range &other) noexcept;
    const_node_range &operator=(const deep::xml::mutable_node_range &other) noexcept;

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

namespace std {

DEEPBASE_XML_VISIBILITY_HIDDEN inline void swap(deep::xml::mutable_node_range &a, deep::xml::mutable_node_range &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

DEEPBASE_XML_VISIBILITY_HIDDEN inline void swap(deep::xml::const_node_range &a, deep::xml::const_node_range &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

} /* std */

#endif /* DEEP_XML_NODERANGE_HPP_INCLUDED */
