#include "deepfw/xml/text.hpp"
#include "deepfw/xml/detail/backend.hpp"

deepfw::xml::text::text(const std::string &c) : deepfw::xml::node(deepfw::xml::detail::get_context())
{
    this->get_context().get_text_handler().construct(this->get_storage(), c);
}

deepfw::xml::text::text(const deepfw::xml::text &other) : deepfw::xml::node(other.get_context())
{
    this->get_context().get_text_handler().copy_construct(this->get_storage(), other.get_storage());
}

deepfw::xml::text::~text()
{
    this->get_context().get_text_handler().destruct(this->get_storage());
}

std::string deepfw::xml::text::contents() const
{
    return this->get_context().get_text_handler().get_contents(this->get_storage());
}

deepfw::xml::text &deepfw::xml::text::operator=(const deepfw::xml::text &other)
{
    this->get_context().get_text_handler().copy_assign(this->get_storage(), other.get_storage());
    return *this;
}

deepfw::xml::text::text(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::node_storage &s)
    : deepfw::xml::node(c)
{
    this->get_context().get_text_handler().move_construct(this->get_storage(), s);
    this->get_context().get_text_handler().destruct(s);
}

deepfw::xml::text::text(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, const deepfw::xml::detail::node_storage &s)
    : deepfw::xml::node(c)
{
    this->get_context().get_text_handler().shared_construct(this->get_storage(), s);
}
