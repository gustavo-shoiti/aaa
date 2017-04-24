#include "deepfw/xml/document.hpp"
#include "deepfw/xml/element.hpp"

deepfw::xml::document::document() : root_element_(DEEPFW_NULLPTR)
{
    this->get_backend().construct(this->storage_);
}

deepfw::xml::document::document(const deepfw::xml::document &other)
    : deepfw::xml::node(other.get_backend()),
      root_element_(DEEPFW_NULLPTR)
{
    this->get_backend().copy_construct(this->storage_, other.storage_);
}

deepfw::xml::document::~document()
{
    if(this->root_element_ != DEEPFW_NULLPTR) {
        delete this->root_element_;
        this->root_element_ = DEEPFW_NULLPTR;
    }

    this->get_backend().destruct(this->storage_);
}

std::string deepfw::xml::document::name() const
{
    return "#document";
}

std::string deepfw::xml::document::value() const
{
    return std::string();
}

deepfw::xml::element *deepfw::xml::document::get_root_element()
{
    if(this->root_element_ == DEEPFW_NULLPTR) {
        deepfw::xml::detail::backend::element_storage es;

        if(this->get_backend().get_root_element(es, this->storage_))
            this->root_element_ = new deepfw::xml::element(this->get_backend(), es);
    }

    return this->root_element_;
}

const deepfw::xml::element *deepfw::xml::document::get_root_element() const
{
    if(this->root_element_ == DEEPFW_NULLPTR) {
        deepfw::xml::detail::backend::element_storage es;

        if(this->get_backend().get_root_element(es, this->storage_))
            this->root_element_ = new deepfw::xml::element(this->get_backend(), es);
    }

    return this->root_element_;
}
deepfw::xml::document &deepfw::xml::document::operator=(const deepfw::xml::document &other)
{
    /* FIXME: garantir que o backend é o mesmo */
    this->get_backend().copy_assign(this->storage_, other.storage_);
    this->root_element_ = DEEPFW_NULLPTR;

    return *this;
}

deepfw::xml::document::document(deepfw::xml::detail::backend::backend_base &b, deepfw::xml::detail::backend::document_storage &s)
    : deepfw::xml::node(b),
      root_element_(DEEPFW_NULLPTR)
{
    this->get_backend().move_construct(this->storage_, s);
}

deepfw::xml::document deepfw::xml::load_document(const std::string &file_name)
{
    deepfw::xml::detail::backend::backend_base *doc_backend = deepfw::xml::detail::backend::get_backend();

    if(doc_backend == DEEPFW_NULLPTR) {
        /* FIXME: informar erro na criação do backend */
    }

    deepfw::xml::detail::backend::document_storage doc_storage;

    if(!doc_backend->construct(doc_storage, file_name)) {
        /* FIXME: informar erro */
        return deepfw::xml::document();
    }

    return deepfw::xml::document(*doc_backend, doc_storage);
}

deepfw::xml::document deepfw::xml::load_document(const char *buffer, std::size_t buffer_size)
{
    deepfw::xml::detail::backend::backend_base *doc_backend = deepfw::xml::detail::backend::get_backend();

    if(doc_backend == DEEPFW_NULLPTR) {
        /* FIXME: informar erro na criação do backend */
    }

    deepfw::xml::detail::backend::document_storage doc_storage;

    if(!doc_backend->construct(doc_storage, buffer, buffer_size)) {
        /* FIXME: informar erro */
        return deepfw::xml::document();
    }

    return deepfw::xml::document(*doc_backend, doc_storage);
}
