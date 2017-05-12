#include "deepfw/xml/node.hpp"
#include "deepfw/xml/detail/backend.hpp"

std::string deepfw::xml::node::name() const
{
    switch(DEEPFW_SCOPEDENUM_GET(this->ctx_.get_node_handler().get_node_type(this->storage_))) {
    case deepfw::xml::detail::backend::node_type::document:
        return "#document";

    case deepfw::xml::detail::backend::node_type::element:
        return this->ctx_.get_element_handler().get_name(this->storage_);
    }

    /* FIXME: utilizar assert/__builtin_unreachable */
    return std::string();
}

std::string deepfw::xml::node::value() const
{
    return std::string();
}

deepfw::xml::node::node(deepfw::xml::detail::backend_context &c) : ctx_(c)
{
}

deepfw::xml::node::~node()
{
}

deepfw::xml::detail::backend_context &deepfw::xml::node::get_context() const
{
    return this->ctx_;
}

deepfw::xml::detail::backend_storage &deepfw::xml::node::get_storage()
{
    return this->storage_;
}

const deepfw::xml::detail::backend_storage &deepfw::xml::node::get_storage() const
{
    return this->storage_;
}
