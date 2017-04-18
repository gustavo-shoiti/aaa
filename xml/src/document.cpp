#include "deepfw/xml/document.hpp"
#include "deepfw/xml/detail/backend/backend_base.hpp"

deepfw::xml::document::document()
{
    deepfw::xml::detail::backend::backend_base *backend = deepfw::xml::detail::backend::get_backend();

    /* FIXME: detect backend creation error */

    this->set_backend_service(backend->get_document_service());
    this->get_backend_service<deepfw::xml::detail::backend::document_service>().construct(this->get_backend_data());
}

deepfw::xml::document::~document()
{
}

deepfw::xml::document deepfw::xml::load_document(const std::string &file_name)
{
    deepfw::xml::document doc;

    if(doc.get_backend_service<deepfw::xml::detail::backend::document_service>().load_from_file(doc.get_backend_data(), file_name)) {
        /* FIXME: error */
    }

    return doc;
}

deepfw::xml::document deepfw::xml::load_document(const char *buffer, std::size_t buffer_size)
{
    deepfw::xml::document doc;

    if(!doc.get_backend_service<deepfw::xml::detail::backend::document_service>().load_from_buffer(doc.get_backend_data(), buffer, buffer_size)) {
        /* FIXME: error */
    }

    return doc;
}
