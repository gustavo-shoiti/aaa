#include "deepfw/xml/document.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/detail/backend.hpp"

deepfw::xml::document::document() : deepfw::xml::node(deepfw::xml::detail::get_context()), root_element_(DEEPFW_NULLPTR)
{
    this->get_context().get_document_handler().construct(this->get_storage());
}

deepfw::xml::document::document(const deepfw::xml::document &other) : deepfw::xml::node(other.get_context()), root_element_(DEEPFW_NULLPTR)
{
    this->get_context().get_document_handler().copy_construct(this->get_storage(), other.get_storage());
}

deepfw::xml::document::~document()
{
    if(this->root_element_ != DEEPFW_NULLPTR)
        delete this->root_element_;

    this->get_context().get_document_handler().destruct(this->get_storage());
}

deepfw::xml::element *deepfw::xml::document::get_root_element()
{
    if(this->root_element_ == DEEPFW_NULLPTR) {
        deepfw::xml::detail::backend_storage storage;

        if(this->get_context().get_document_handler().get_root_element(storage, this->get_storage())) {
            this->root_element_ = new deepfw::xml::element(this->get_context(), storage);
            this->get_context().get_element_handler().destruct(storage);
        }
    }

    return this->root_element_;
}

const deepfw::xml::element *deepfw::xml::document::get_root_element() const
{
    return const_cast<deepfw::xml::document *>(this)->get_root_element();
}

deepfw::xml::document &deepfw::xml::document::operator=(const deepfw::xml::document &other)
{
    if(this->root_element_ != DEEPFW_NULLPTR) {
        delete this->root_element_;
        this->root_element_ = DEEPFW_NULLPTR;
    }

    this->get_context().get_document_handler().copy_assign(this->get_storage(), other.get_storage());
    return *this;
}

deepfw::xml::document::document(deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s)
    : deepfw::xml::node(c),
      root_element_(DEEPFW_NULLPTR)
{
    this->get_context().get_document_handler().shared_construct(this->get_storage(), s);
}

deepfw::xml::document deepfw::xml::load_document(const std::string &file_name)
{
    deepfw::xml::detail::backend_context &ctx = deepfw::xml::detail::get_context();
    deepfw::xml::detail::backend_storage storage;

    if(!ctx.get_document_handler().construct_from_file(storage, file_name)) {
        /* FIXME: set error */
        return deepfw::xml::document();
    }

    deepfw::xml::document doc(ctx, storage);

    ctx.get_document_handler().destruct(storage);

    return doc;
}

deepfw::xml::document deepfw::xml::load_document(const char *buffer, std::size_t buffer_size)
{
    deepfw::xml::detail::backend_context &ctx = deepfw::xml::detail::get_context();
    deepfw::xml::detail::backend_storage storage;

    if(!ctx.get_document_handler().construct_from_buffer(storage, buffer, buffer_size)) {
        /* FIXME: set error */
        return deepfw::xml::document();
    }

    deepfw::xml::document doc(ctx, storage);

    ctx.get_document_handler().destruct(storage);

    return doc;
}
