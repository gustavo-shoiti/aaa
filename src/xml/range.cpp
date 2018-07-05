#include "deepfw/xml/range.hpp"
#include "deepfw/xml/document.hpp"

deep::xml::attribute_list& deep::xml::attr_range(deep::xml::element &e)
{
    return e.get_attribute_list();
}

const deep::xml::attribute_list& deep::xml::attr_range(const deep::xml::element &e)
{
    return e.get_attribute_list();
}

deep::xml::namespace_list& deep::xml::namespace_range(deep::xml::element &e)
{
    return e.get_declared_namespaces();
}

const deep::xml::namespace_list& deep::xml::namespace_range(const deep::xml::element &e)
{
    return e.get_declared_namespaces();
}

deep::xml::node_list& deep::xml::node_range(deep::xml::element &e)
{
    return e.get_nodes();
}

const deep::xml::node_list& deep::xml::node_range(const deep::xml::element &e)
{
    return e.get_nodes();
}

deep::xml::node_list& deep::xml::node_range(deep::xml::document &d)
{
    return d.get_node_list();
}

const deep::xml::node_list& deep::xml::node_range(const deep::xml::document &d)
{
    return d.get_node_list();
}
