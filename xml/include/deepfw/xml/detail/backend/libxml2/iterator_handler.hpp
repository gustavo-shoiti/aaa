#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ITERATOR_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ITERATOR_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"
#include "deepfw/xml/detail/backend/libxml2/element_handler.hpp"
#include "deepfw/xml/detail/backend/libxml2/document_handler.hpp"
#include "deepfw/xml/detail/backend/libxml2/text_handler.hpp"
#include "deepfw/xml/detail/backend/libxml2/cdata_section_handler.hpp"

#include <libxml/tree.h>

#include <stdexcept>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

class backend_impl;

class DEEPFW_XMLLIBRARY_PRIVATE iterator_handler
{
public:
    explicit iterator_handler(deepfw::xml::detail::backend::libxml2::backend_impl &ctx); /* [C++11]: noexcept */

    void construct_begin(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper it_storage, deepfw::xml::detail::backend::libxml2::const_backend_data_helper node_storage);
    void construct_end(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper it_storage, deepfw::xml::detail::backend::libxml2::const_backend_data_helper node_storage);
    void destruct(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper storage);
    void copy_construct(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper source);
    void copy_assign(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper source);

    void to_next(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper storage);
    void to_previous(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper storage);
    bool is_equals(deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper a, deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper b);
    void get_node(deepfw::xml::detail::backend::libxml2::backend_data_helper node_storage, deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper it_storage);

private:
    deepfw::xml::detail::backend::libxml2::backend_impl &ctx_;
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

/*
* A inclusão destes arquivos é feita aqui para evitar problemas com
* recursividade e para permitir a dependencia circular.
*/
#include "deepfw/xml/detail/backend/libxml2/backend_impl.hpp"
/* */

inline deepfw::xml::detail::backend::libxml2::iterator_handler::iterator_handler(deepfw::xml::detail::backend::libxml2::backend_impl &ctx)
    : ctx_(ctx)
{
}

inline void deepfw::xml::detail::backend::libxml2::iterator_handler::construct_begin(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper it_storage,
                                                                                     deepfw::xml::detail::backend::libxml2::const_backend_data_helper node_storage)
{
    it_storage = new deepfw::xml::detail::backend::libxml2::backend_iterator_data;
    it_storage->previous_ = DEEPFW_NULLPTR;

    if(node_storage->node_ == DEEPFW_NULLPTR)
        it_storage->current_ = DEEPFW_NULLPTR;
    else
        it_storage->current_ = node_storage->node_->children;
}

inline void deepfw::xml::detail::backend::libxml2::iterator_handler::construct_end(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper it_storage,
                                                                                   deepfw::xml::detail::backend::libxml2::const_backend_data_helper node_storage)
{
    it_storage = new deepfw::xml::detail::backend::libxml2::backend_iterator_data;
    it_storage->current_ = DEEPFW_NULLPTR;

    if(node_storage->node_ == DEEPFW_NULLPTR)
        it_storage->previous_ = DEEPFW_NULLPTR;
    else
        it_storage->previous_ = node_storage->node_->last;
}

inline void deepfw::xml::detail::backend::libxml2::iterator_handler::destruct(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper storage)
{
    delete storage.get();
    storage = DEEPFW_NULLPTR;
}

inline void deepfw::xml::detail::backend::libxml2::iterator_handler::copy_construct(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper target,
                                                                                    deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper source)
{
    target = new deepfw::xml::detail::backend::libxml2::backend_iterator_data;
    target->current_ = source->current_;
    target->previous_ = source->previous_;
}

inline void deepfw::xml::detail::backend::libxml2::iterator_handler::copy_assign(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper target,
                                                                                 deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper source)
{
    target->current_ = source->current_;
    target->previous_ = source->previous_;
}

inline void deepfw::xml::detail::backend::libxml2::iterator_handler::to_next(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper storage)
{
    if(storage->current_ != DEEPFW_NULLPTR) {
        storage->previous_ = storage->current_;
        storage->current_ = storage->current_->next;
    }
}

inline void deepfw::xml::detail::backend::libxml2::iterator_handler::to_previous(deepfw::xml::detail::backend::libxml2::backend_iterator_data_helper storage)
{
    if(storage->previous_ != DEEPFW_NULLPTR) {
        storage->current_ = storage->previous_;
        storage->previous_ = storage->previous_->prev;
    }
}

inline bool deepfw::xml::detail::backend::libxml2::iterator_handler::is_equals(deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper a,
                                                                               deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper b)
{
    return a->current_ == b->current_;
}

inline void deepfw::xml::detail::backend::libxml2::iterator_handler::get_node(deepfw::xml::detail::backend::libxml2::backend_data_helper node_storage,
                                                                              deepfw::xml::detail::backend::libxml2::const_backend_iterator_data_helper it_storage)
{
    switch(it_storage->current_->type) {
    case XML_ELEMENT_NODE:
        this->ctx_.get_element_handler().adopt(node_storage, it_storage->current_);
        return;

    case XML_DOCUMENT_NODE:
        this->ctx_.get_document_handler().adopt(node_storage, reinterpret_cast<xmlDoc *>(it_storage->current_));
        return;

    case XML_TEXT_NODE:
        this->ctx_.get_text_handler().adopt(node_storage, it_storage->current_);
        return;

    case XML_CDATA_SECTION_NODE:
        this->ctx_.get_cdata_section_handler().adopt(node_storage, it_storage->current_);
        return;

    case XML_ATTRIBUTE_NODE:
    case XML_ENTITY_REF_NODE:
    case XML_ENTITY_NODE:
    case XML_PI_NODE:
    case XML_COMMENT_NODE:
    case XML_DOCUMENT_TYPE_NODE:
    case XML_DOCUMENT_FRAG_NODE:
    case XML_NOTATION_NODE:
    case XML_HTML_DOCUMENT_NODE:
    case XML_DTD_NODE:
    case XML_ELEMENT_DECL:
    case XML_ATTRIBUTE_DECL:
    case XML_ENTITY_DECL:
    case XML_NAMESPACE_DECL:
    case XML_XINCLUDE_START:
    case XML_XINCLUDE_END:
#ifdef LIBXML_DOCB_ENABLED
    case XML_DOCB_DOCUMENT_NODE:
#endif
        break;
    }

    throw std::logic_error("Tipo de nó não implementado! <criar exception apropriada>"); /* FIXME: criar exception apropriada para este erro */
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ITERATOR_HANDLER_HPP_INCLUDED */
