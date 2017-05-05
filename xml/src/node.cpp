#include "deepfw/xml/node.hpp"
#include "deepfw/xml/detail/backend/backend_context.hpp"

std::string deepfw::xml::node::name() const
{
    return this->ctx_.get_node_handler().get_name(this->storage_);
}

std::string deepfw::xml::node::value() const
{
    return this->ctx_.get_node_handler().get_value(this->storage_);
}

deepfw::xml::node::node(deepfw::xml::detail::backend::backend_context &c) : ctx_(c)
{
}

deepfw::xml::node::~node()
{
}

deepfw::xml::detail::backend::backend_context &deepfw::xml::node::get_context() const
{
    return this->ctx_;
}

deepfw::xml::detail::backend::generic_storage &deepfw::xml::node::get_storage()
{
    return this->storage_;
}

const deepfw::xml::detail::backend::generic_storage &deepfw::xml::node::get_storage() const
{
    return this->storage_;
}
