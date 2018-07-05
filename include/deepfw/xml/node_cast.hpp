#ifndef __DEEP_XML_NODE_CAST_HPP_INCLUDED
#define __DEEP_XML_NODE_CAST_HPP_INCLUDED

#include "deepfw/xml/node.hpp"

#include <typeinfo>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

template <typename T> T * node_cast_impl(deep::xml::node *) noexcept = delete;
template <typename T> const T * node_cast_impl(const deep::xml::node *) noexcept = delete;

template <> deep::xml::document * node_cast_impl(deep::xml::node *) noexcept;
template <> deep::xml::element * node_cast_impl(deep::xml::node *) noexcept;
template <> deep::xml::text * node_cast_impl(deep::xml::node *) noexcept;
template <> deep::xml::cdata_section * node_cast_impl(deep::xml::node *) noexcept;

template <> const deep::xml::document * node_cast_impl(const deep::xml::node *) noexcept;
template <> const deep::xml::element * node_cast_impl(const deep::xml::node *) noexcept;
template <> const deep::xml::text * node_cast_impl(const deep::xml::node *) noexcept;
template <> const deep::xml::cdata_section * node_cast_impl(const deep::xml::node *) noexcept;

template <typename T> deep::xml::node_type get_node_type() = delete;

template <> deep::xml::node_type get_node_type<deep::xml::document>();
template <> deep::xml::node_type get_node_type<deep::xml::element>();
template <> deep::xml::node_type get_node_type<deep::xml::text>();
template <> deep::xml::node_type get_node_type<deep::xml::cdata_section>();

template <typename T> typename std::enable_if<std::is_pointer<T>::value, T>::type node_cast(deep::xml::node *n)
{
    if(n == nullptr)
        return nullptr;

    return node_cast_impl<typename std::remove_cv<typename std::remove_pointer<T>::type>::type>(n);
}

template <typename T> typename std::enable_if<std::is_pointer<T>::value && std::is_const<typename std::remove_pointer<T>::type>::value, T>::type node_cast(const deep::xml::node *n)
{
    if(n == nullptr)
        return nullptr;

    return node_cast_impl<typename std::remove_cv<typename std::remove_pointer<T>::type>::type>(n);
}

template <typename T> typename std::enable_if<std::is_lvalue_reference<T>::value, T>::type node_cast(deep::xml::node &n)
{
    if(n.get_type() != deep::xml::get_node_type<typename std::decay<T>::type>())
        throw std::bad_cast{};

    return * deep::xml::node_cast<typename std::remove_reference<T>::type *>(&n);
}

template <typename T> typename std::enable_if<std::is_lvalue_reference<T>::value && std::is_const<typename std::remove_reference<T>::type>::value, T>::type node_cast(const deep::xml::node &n)
{
    if(n.get_type() != deep::xml::get_node_type<typename std::decay<T>::type>())
        throw std::bad_cast{};

    return * deep::xml::node_cast<const typename std::remove_reference<T>::type *>(&n);
}

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_NODE_CAST_HPP_INCLUDED */
