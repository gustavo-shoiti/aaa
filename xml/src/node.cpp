#include "deepfw/xml/node.hpp"

std::string deepfw::xml::node::name() const
{
    return this->service_backend_->get_node_name(this->backend_data_);
}

std::string deepfw::xml::node::value() const
{
    return this->service_backend_->get_node_value(this->backend_data_);
}

deepfw::xml::node::node() : service_backend_(DEEPFW_NULLPTR)
{
}

deepfw::xml::node::node(const deepfw::xml::node &other) : service_backend_(other.service_backend_)
{
    if(this->service_backend_ != DEEPFW_NULLPTR)
        this->service_backend_->copy_construct(this->backend_data_, other.backend_data_);
}

deepfw::xml::node::~node()
{
    if(this->service_backend_ != DEEPFW_NULLPTR)
        this->service_backend_->destruct(this->backend_data_);
}

void deepfw::xml::node::set_backend_service(deepfw::xml::detail::backend::service_base &svc)
{
    this->service_backend_ = &svc;
}

deepfw::xml::detail::node_storage &deepfw::xml::node::get_backend_data()
{
    return this->backend_data_;
}

const deepfw::xml::detail::node_storage &deepfw::xml::node::get_backend_data() const
{
    return this->backend_data_;
}

deepfw::xml::node &deepfw::xml::node::operator=(const deepfw::xml::node &other)
{
    /* FIXME: lançar exception se os backends não forem o mesmo */

    if(this->service_backend_ != DEEPFW_NULLPTR)
        this->service_backend_->copy_assign(this->backend_data_, other.backend_data_);

    return *this;
}
