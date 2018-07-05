#include "deepfw/xml/node.hpp"
#include "deepfw/xml/detail/node_data.hpp"

DEEPFW_DEFINE_PIMPL(deep::xml::node, deep::xml::detail::node_data);

deep::xml::nullnode_t deep::xml::nullnode;

deep::xml::node::node(deep::xml::nullnode_t)
{
}

/* Copy constructor */
deep::xml::node::node(const deep::xml::document &document)
{
    deepfw::core::pimpl::construct_data(this, document);
}

deep::xml::node::node(const deep::xml::element &element)
{
    deepfw::core::pimpl::construct_data(this, element);
}

deep::xml::node::node::node(const deep::xml::text &text)
{
    deepfw::core::pimpl::construct_data(this, text);
}

deep::xml::node::node::node(const deep::xml::cdata_section &cdata_section)
{
    deepfw::core::pimpl::construct_data(this, cdata_section);
}

/* Move constructor */
deep::xml::node::node(deep::xml::document &&document)
{
    deepfw::core::pimpl::construct_data(this, std::move(document));
}

deep::xml::node::node(deep::xml::element &&element)
{
    deepfw::core::pimpl::construct_data(this, std::move(element));
}

deep::xml::node::node::node(deep::xml::text &&text)
{
    deepfw::core::pimpl::construct_data(this, std::move(text));
}

deep::xml::node::node::node(deep::xml::cdata_section &&cdata_section)
{
    deepfw::core::pimpl::construct_data(this, std::move(cdata_section));
}

deep::xml::node::node(const node &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::xml::node::node(node &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::xml::node::~node()
{
    deepfw::core::pimpl::destruct_data(this);
}

deep::xml::node_type deep::xml::node::get_type() const
{
    DEEPFW_D(this);
    return d.type_;
}

deep::xml::node& deep::xml::node::operator=(nullnode_t)
{
    DEEPFW_D(this);
    d.get_manager(d.type_).destruct(&d.u_);
    return * this;
}

deep::xml::node& deep::xml::node::operator=(const deep::xml::node &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::xml::node& deep::xml::node::operator=(deep::xml::node &&other)
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}


