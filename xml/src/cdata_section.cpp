#include "deepfw/xml/cdata_section.hpp"
#include "deepfw/xml/detail/backend.hpp"

deepfw::xml::cdata_section::cdata_section(const std::string &c) : deepfw::xml::node(deepfw::xml::detail::get_context())
{
    this->get_context().get_cdata_section_handler().construct(this->get_storage(), c);
}

deepfw::xml::cdata_section::cdata_section(const deepfw::xml::cdata_section &other) : deepfw::xml::node(other.get_context())
{
    this->get_context().get_cdata_section_handler().copy_construct(this->get_storage(), other.get_storage());
}

deepfw::xml::cdata_section::~cdata_section()
{
    this->get_context().get_cdata_section_handler().destruct(this->get_storage());
}

std::string deepfw::xml::cdata_section::contents() const
{
    return this->get_context().get_cdata_section_handler().get_contents(this->get_storage());
}

deepfw::xml::cdata_section &deepfw::xml::cdata_section::operator=(const deepfw::xml::cdata_section &other)
{
    this->get_context().get_cdata_section_handler().copy_assign(this->get_storage(), other.get_storage());
    return *this;
}

deepfw::xml::cdata_section::cdata_section(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s)
    : deepfw::xml::node(c)
{
    this->get_context().get_cdata_section_handler().move_construct(this->get_storage(), s);
    this->get_context().get_cdata_section_handler().destruct(s);
}

deepfw::xml::cdata_section::cdata_section(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s)
    : deepfw::xml::node(c)
{
    this->get_context().get_cdata_section_handler().shared_construct(this->get_storage(), s);
}
