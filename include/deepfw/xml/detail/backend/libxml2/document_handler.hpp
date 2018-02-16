#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_DOCUMENT_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_DOCUMENT_HANDLER_HPP_INCLUDED

#include "deepfw/core/byte_array.hpp"
#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"
#include "deepfw/xml/detail/backend/libxml2/element_handler.hpp"

#include <libxml/tree.h>

#include <string>
#include <functional>
#include <cstring>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

class backend_impl;

class DEEPBASE_XMLLIBRARY_HIDDEN document_handler
{
public:
    explicit document_handler(deepfw::xml::detail::backend::libxml2::backend_impl &ctx); /* [C++11]: noexcept */

    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage); /* [C++11]: noexcept */
    void destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage); /* [C++11]: noexcept */
    void copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void move_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::backend_data_helper source);
    void shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);

    void adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlDoc *doc);
    bool construct_from_file(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &file);
    bool construct_from_buffer(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const char *buffer, std::size_t buffer_size);
    bool save_to_file(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage, const std::string &file);
    bool save_to_buffer(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage, deepfw::core::byte_array &buffer);

    bool get_root_element(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void append_child(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, deepfw::xml::detail::backend::libxml2::backend_data_helper child);

private:
    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlDoc *doc);

    deepfw::xml::detail::backend::libxml2::backend_impl &ctx_;
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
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
    this->construct(storage, nullptr);
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage)
{
    if(storage->deref() == 0) {
        if(storage->document_ != nullptr && !storage->is_foreign())
            this->ctx_.get_functions()->xmlFreeDoc(storage->document_);

        storage->document_ = nullptr;
    }

    storage.destruct();
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    xmlDoc * doc = nullptr;

    if(source->document_ != nullptr) {
        doc = this->ctx_.get_functions()->xmlCopyDoc(source->document_, 1);

        if(doc == nullptr) {
            /* FIXME: set error */
        }
    }

    this->construct(target, doc);
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::move_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                    deepfw::xml::detail::backend::libxml2::backend_data_helper source)
{
    target.construct(deepfw::xml::detail::backend::libxml2::move_backend_data_t(), std::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    target.construct(std::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlDoc *doc)
{
    this->construct(storage, doc);
    storage->make_foreign();
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::construct_from_file(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &file)
{
    xmlDoc * const doc = this->ctx_.get_functions()->xmlReadFile(file.c_str(), nullptr, 0);

    if(doc == nullptr) {
        /* FIXME: set error */
        return false;
    }

    this->construct(storage, doc);

    return true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::construct_from_buffer(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const char *buffer, std::size_t buffer_size)
{
    /* FIXME: integer overflow */
    xmlDoc * const doc = this->ctx_.get_functions()->xmlReadMemory(buffer, static_cast<int>(buffer_size), nullptr, nullptr, 0);

    if(doc == nullptr) {
        /* FIXME: set error */
        return false;
    }

    this->construct(storage, doc);

    return true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::save_to_file(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage, const std::string &file)
{
    if(storage->document_ == nullptr) {
        /* FIXME: set error */
        return false;
    }

    if(this->ctx_.get_functions()->xmlSaveFileEnc(file.c_str(), storage->document_, "UTF-8") == -1) {
        /* FIXME: set error */
        return false;
    }

    return true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::save_to_buffer(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage, deepfw::core::byte_array &buffer)
{
    if(storage->document_ == nullptr) {
        /* FIXME: set error */
        return false;
    }

    xmlChar *temp = nullptr;
    int sizeXml = 0;
    this->ctx_.get_functions()->xmlDocDumpMemoryEnc(storage->document_, &temp, &sizeXml, "UTF-8");

    if(sizeXml == 0 || temp == nullptr)
        return false;

    buffer.assign(temp, temp + sizeXml);

    this->ctx_.get_functions()->xmlFree(temp);

    return true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::get_root_element(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    if(source->document_ == nullptr)
        return false;

    xmlNode * const node = this->ctx_.get_functions()->xmlDocGetRootElement(source->document_);

    if(node == nullptr)
        return false;

    this->ctx_.get_element_handler().adopt(target, node);

    return true;
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::append_child(deepfw::xml::detail::backend::libxml2::backend_data_helper storage,
                                                                                  deepfw::xml::detail::backend::libxml2::backend_data_helper child)
{
    if(child->node_ == nullptr) {
        /* FIXME: set error */
        return;
    }

    if(storage->document_ == nullptr) {
        xmlDoc * const doc = this->ctx_.get_functions()->xmlNewDoc(nullptr);

        if(doc == nullptr) {
            /* FIXME: set error */
            return;
        }

        storage->document_ = doc;
    }

    xmlNode *inserted_node = this->ctx_.get_functions()->xmlAddChild(storage->node_, child->node_);

    if(inserted_node != nullptr) {
        child->node_ = inserted_node;
        child->make_foreign();
    } else {
        /* FIXME: set error */
    }
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlDoc *doc)
{
    storage.construct(deepfw::xml::node_type::document);
    storage->document_ = doc;
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_DOCUMENT_HANDLER_HPP_INCLUDED */
