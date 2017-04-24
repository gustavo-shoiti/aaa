#include "deepfw/xml/node.hpp"

deepfw::xml::node::node()
{
    /* FIXME: detect backend creation error */
    this->backend_ = deepfw::xml::detail::backend::get_backend();
}

deepfw::xml::node::node(deepfw::xml::detail::backend::backend_base &b)
    : backend_(&b)
{
}

deepfw::xml::node::~node()
{
}

deepfw::xml::detail::backend::backend_base &deepfw::xml::node::get_backend() const
{
    return *this->backend_;
}
