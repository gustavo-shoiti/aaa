#ifndef DEEP_XML_ATTRIBUTERANGE_HPP_INCLUDED
#define DEEP_XML_ATTRIBUTERANGE_HPP_INCLUDED

#include "deep/xml/config.h"
#include "deep/xml/attribute.hpp"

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

class const_attribute_range;

class DEEPBASE_XML_VISIBILITY_CLASS mutable_attribute_range
{
    using list_type = deep::core::double_linked_list<deep::xml::attribute>;

public:
    struct pimpl_allocator_type;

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
    
    mutable_attribute_range();
    explicit mutable_attribute_range(deep::xml::detail::element_data &data) noexcept;
    mutable_attribute_range(mutable_attribute_range &&other) noexcept;
    mutable_attribute_range(const mutable_attribute_range &other) noexcept;
    ~mutable_attribute_range();

    void swap(mutable_attribute_range &other) noexcept;
    pointer append(const deep::xml::attribute &attr, deep::core::result::stack &rs);
    pointer prepend(const deep::xml::attribute &attr, deep::core::result::stack &rs);
    iterator insert(const_iterator pos, const deep::xml::attribute &attr, deep::core::result::stack &rs);
    iterator erase(const_iterator pos, deep::core::result::stack &rs);
    void remove(const std::string &name, const std::string &ns_prefix, deep::core::result::stack &rs);
    iterator find(const std::string &name, const std::string &ns_prefix);
    const_iterator find(const std::string &name, const std::string &ns_prefix) const;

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

    mutable_attribute_range &operator=(mutable_attribute_range &&other) noexcept;
    mutable_attribute_range &operator=(const mutable_attribute_range &other) noexcept;

private:
    friend deep::xml::const_attribute_range;

    deep::core::pimpl::storage<mutable_attribute_range> impl_;
};

class DEEPBASE_XML_VISIBILITY_CLASS const_attribute_range
{
    using list_type = deep::core::double_linked_list<deep::xml::attribute>;

public:
    struct pimpl_allocator_type;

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

    const_attribute_range();    
    explicit const_attribute_range(const deep::xml::detail::element_data &data) noexcept;
    const_attribute_range(const_attribute_range &&other) noexcept;
    const_attribute_range(const const_attribute_range &other) noexcept;
    const_attribute_range(const deep::xml::mutable_attribute_range &other) noexcept;
    ~const_attribute_range();

    void swap(const_attribute_range &other) noexcept;
    const_iterator find(const std::string &name, const std::string &ns_prefix) const;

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

    const_attribute_range &operator=(const_attribute_range &&other) noexcept;
    const_attribute_range &operator=(const const_attribute_range &other) noexcept;
    const_attribute_range &operator=(const deep::xml::mutable_attribute_range &other) noexcept;

private:
    deep::core::pimpl::storage<const_attribute_range> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

namespace std {

DEEPBASE_XML_VISIBILITY_HIDDEN inline void swap(deep::xml::mutable_attribute_range &a, deep::xml::mutable_attribute_range &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

DEEPBASE_XML_VISIBILITY_HIDDEN inline void swap(deep::xml::const_attribute_range &a, deep::xml::const_attribute_range &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

} /* std */

#endif /* DEEP_XML_ATTRIBUTERANGE_HPP_INCLUDED */
