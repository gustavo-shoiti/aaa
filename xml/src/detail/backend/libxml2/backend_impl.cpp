#include "deepfw/xml/detail/backend/libxml2/backend_impl.hpp"

deepfw::xml::detail::backend::libxml2::backend_impl::backend_impl()
{
}

deepfw::xml::detail::backend::libxml2::backend_impl::~backend_impl()
{
}

deepfw::xml::detail::backend::document_service &deepfw::xml::detail::backend::libxml2::backend_impl::get_document_service()
{
    return this->document_service_;
}

deepfw::xml::detail::backend::element_service &deepfw::xml::detail::backend::libxml2::backend_impl::get_element_service()
{
    return this->element_service_;
}
