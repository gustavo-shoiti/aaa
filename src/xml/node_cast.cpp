#include "deepfw/xml/node_cast.hpp"
#include "deepfw/xml/detail/node_data.hpp"

DEEPFW_DEFINE_PIMPL(deep::xml::node, deep::xml::detail::node_data)

template <> deep::xml::document * deep::xml::node_cast_impl(deep::xml::node *n) noexcept
{
    return &deepfw::core::pimpl::get_data(n).u_.document_;
}

template <> deep::xml::element * deep::xml::node_cast_impl(deep::xml::node *n) noexcept
{
    return &deepfw::core::pimpl::get_data(n).u_.element_;
}

template <> deep::xml::text * deep::xml::node_cast_impl(deep::xml::node *n) noexcept
{
    return &deepfw::core::pimpl::get_data(n).u_.text_;
}

template <> deep::xml::cdata_section * deep::xml::node_cast_impl(deep::xml::node *n) noexcept
{
    return &deepfw::core::pimpl::get_data(n).u_.cdata_section_;
}

template <> const deep::xml::document * deep::xml::node_cast_impl(const deep::xml::node *n) noexcept
{
    return &deepfw::core::pimpl::get_data(n).u_.document_;
}

template <> const deep::xml::element * deep::xml::node_cast_impl(const deep::xml::node *n) noexcept
{
    return &deepfw::core::pimpl::get_data(n).u_.element_;
}

template <> const deep::xml::text * deep::xml::node_cast_impl(const deep::xml::node *n) noexcept
{
    return &deepfw::core::pimpl::get_data(n).u_.text_;
}

template <> const deep::xml::cdata_section * deep::xml::node_cast_impl(const deep::xml::node *n) noexcept
{
    return &deepfw::core::pimpl::get_data(n).u_.cdata_section_;
}

template <> deep::xml::node_type deep::xml::get_node_type<deep::xml::document>()
{
    return deep::xml::node_type::document;
}

template <> deep::xml::node_type deep::xml::get_node_type<deep::xml::element>()
{
    return deep::xml::node_type::element;
}

template <> deep::xml::node_type deep::xml::get_node_type<deep::xml::text>()
{
    return deep::xml::node_type::text;
}

template <> deep::xml::node_type deep::xml::get_node_type<deep::xml::cdata_section>()
{
    return deep::xml::node_type::cdata_section;
}

