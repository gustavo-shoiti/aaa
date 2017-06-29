#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_DOCUMENT_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_DOCUMENT_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"
#include "deepfw/xml/detail/backend/libxml2/element_handler.hpp"

#include <libxml/tree.h>

#include <string>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

class backend_impl;

class DEEPFW_XMLLIBRARY_PRIVATE document_handler
{
public:
    explicit document_handler(deepfw::xml::detail::backend::libxml2::backend_impl &ctx); /* [C++11]: noexcept */

    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage); /* [C++11]: noexcept */
    void destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage); /* [C++11]: noexcept */
    void copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void move_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::backend_data_helper source);
    void shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::backend_data_helper source);

    void adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlDoc *doc);
    bool construct_from_file(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &file);
    bool construct_from_buffer(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const char *buffer, std::size_t buffer_size);
    bool save_to_file(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage, const std::string &file);

    bool get_root_element(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void append_child(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, deepfw::xml::detail::backend::libxml2::backend_data_helper child);

private:
    static deepfw::xml::detail::backend::libxml2::backend_data shared_static_data_;

    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlDoc *doc);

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

inline deepfw::xml::detail::backend::libxml2::document_handler::document_handler(deepfw::xml::detail::backend::libxml2::backend_impl &ctx)
    : ctx_(ctx)
{
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage)
{
    storage = &deepfw::xml::detail::backend::libxml2::document_handler::shared_static_data_;
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage)
{
    if(storage == &deepfw::xml::detail::backend::libxml2::document_handler::shared_static_data_)
        return;

    if(storage->deref() == 0) {
        if(storage->document_ != DEEPFW_NULLPTR && !storage->foreign_)
            xmlFreeDoc(storage->document_);

        delete storage.get();
    }

    storage = &deepfw::xml::detail::backend::libxml2::document_handler::shared_static_data_;
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    if(source == &deepfw::xml::detail::backend::libxml2::document_handler::shared_static_data_) {
        target = &deepfw::xml::detail::backend::libxml2::document_handler::shared_static_data_;
    } else {
        xmlDoc * const doc = xmlCopyDoc(source->document_, 1);

        if(doc != DEEPFW_NULLPTR) {
            this->construct(target, doc);
        } else {
            this->construct(target);
            /* FIXME: set error */
        }
    }
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::move_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                    deepfw::xml::detail::backend::libxml2::backend_data_helper source)
{
    target = source.get();
    source = &deepfw::xml::detail::backend::libxml2::document_handler::shared_static_data_;
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::backend_data_helper source)
{
    target = source.get();

    if(target != &deepfw::xml::detail::backend::libxml2::document_handler::shared_static_data_)
        target->ref();
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlDoc *doc)
{
    this->construct(storage, doc);
    storage->foreign_ = true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::construct_from_file(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &file)
{
    xmlDoc * const doc = xmlReadFile(file.c_str(), DEEPFW_NULLPTR, 0);

    if(doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return false;
    }

    this->construct(storage, doc);

    return true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::construct_from_buffer(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const char *buffer, std::size_t buffer_size)
{
    /* FIXME: integer overflow */
    xmlDoc * const doc = xmlReadMemory(buffer, static_cast<int>(buffer_size), DEEPFW_NULLPTR, DEEPFW_NULLPTR, 0);

    if(doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return false;
    }

    this->construct(storage, doc);

    return true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::save_to_file(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage, const std::string &file)
{
    if(storage == &deepfw::xml::detail::backend::libxml2::document_handler::shared_static_data_) {
        /* FIXME: set error */
        return false;
    }

    if(xmlSaveFileEnc(file.c_str(), storage->document_, "UTF-8") == -1) {
        /* FIXME: set error */
        return false;
    }

    return true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::get_root_element(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    if(source->document_ == DEEPFW_NULLPTR)
        return false;

    xmlNode * const node = xmlDocGetRootElement(source->document_);

    if(node == DEEPFW_NULLPTR)
        return false;

    this->ctx_.get_element_handler().adopt(target, node);

    return true;
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::append_child(deepfw::xml::detail::backend::libxml2::backend_data_helper storage,
                                                                                  deepfw::xml::detail::backend::libxml2::backend_data_helper child)
{
    if(child->node_ == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return;
    }

    if(storage == &deepfw::xml::detail::backend::libxml2::document_handler::shared_static_data_) {
        xmlDoc * const doc = xmlNewDoc(DEEPFW_NULLPTR);

        if(doc == DEEPFW_NULLPTR) {
            /* FIXME: set error */
            return;
        }

        this->construct(storage, doc);
    }

    if(xmlAddChild(storage->node_, child->node_) != DEEPFW_NULLPTR) {
        child->foreign_ = true;
    } else {
        /* FIXME: set error */
    }
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlDoc *doc)
{
    storage = new deepfw::xml::detail::backend::libxml2::backend_data(deepfw::xml::node_type::document);
    storage->document_ = doc;
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_DOCUMENT_HANDLER_HPP_INCLUDED */
