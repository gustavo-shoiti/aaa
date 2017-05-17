#include "deepfw/xml/element.hpp"
#include "deepfw/xml/detail/backend.hpp"

deepfw::xml::element::element(const std::string &name) : deepfw::xml::node(deepfw::xml::detail::get_context())
{
    this->get_context().get_element_handler().construct(this->get_storage(), name);
}

deepfw::xml::element::element(const deepfw::xml::element &other) : deepfw::xml::node(other.get_context())
{
    this->get_context().get_element_handler().copy_construct(this->get_storage(), other.get_storage());
}

deepfw::xml::element::~element()
{
    this->get_context().get_element_handler().destruct(this->get_storage());
}

deepfw::xml::element &deepfw::xml::element::operator=(const deepfw::xml::element &other)
{
    this->get_context().get_element_handler().copy_assign(this->get_storage(), other.get_storage());
    return *this;
}

deepfw::xml::element::element(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s)
    : deepfw::xml::node(c)
{
    this->get_context().get_element_handler().move_construct(this->get_storage(), s);
    this->get_context().get_element_handler().destruct(s);
}

deepfw::xml::element::element(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s)
    : deepfw::xml::node(c)
{
    this->get_context().get_element_handler().shared_construct(this->get_storage(), s);
}
