#include "deepfw/xml/element.hpp"

deepfw::xml::element::element(const std::string &name)
{
    this->get_backend().construct(this->storage_, name);
}

deepfw::xml::element::element(const deepfw::xml::element &other) : deepfw::xml::node(other.get_backend())
{
    this->get_backend().copy_construct(this->storage_, other.storage_);
}

deepfw::xml::element::~element()
{
    this->get_backend().destruct(this->storage_);
}

std::string deepfw::xml::element::name() const
{
    return this->get_backend().get_name(this->storage_);
}

std::string deepfw::xml::element::value() const
{
    return std::string();
}

deepfw::xml::element &deepfw::xml::element::operator=(const deepfw::xml::element &other)
{
    /* FIXME: garantir que o backend é o mesmo */
    this->get_backend().copy_assign(this->storage_, other.storage_);

    return *this;
}

deepfw::xml::element::element(deepfw::xml::detail::backend::backend_base &b, deepfw::xml::detail::backend::element_storage &s)
    : deepfw::xml::node(b)
{
    this->get_backend().move_construct(this->storage_, s);
}
