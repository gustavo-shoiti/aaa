#include "deepfw/xml/element.hpp"
#include "deepfw/xml/detail/backend/backend_base.hpp"

deepfw::xml::element::element(const std::string &name)
{
    deepfw::xml::detail::backend::backend_base *backend = deepfw::xml::detail::backend::get_backend();

    /* FIXME: detect backend creation error */

    this->set_backend_service(backend->get_element_service());
    this->get_backend_service<deepfw::xml::detail::backend::element_service>().construct(this->get_backend_data(), name);
}

deepfw::xml::element::~element()
{
}
