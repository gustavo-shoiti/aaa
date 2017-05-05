#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_DOCUMENT_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_DOCUMENT_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/generic_storage.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"
#include "deepfw/xml/detail/backend/libxml2/element_handler.hpp"

#include <libxml/tree.h>

#include <algorithm> /* [C++11]: incluir <utility> para o std::swap */
#include <string>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

struct DEEPFW_XMLLIBRARY_PRIVATE document_handler
{
    explicit document_handler(deepfw::xml::detail::backend::libxml2::backend &ctx); /* [C++11]: noexcept */

    void construct(deepfw::xml::detail::backend::generic_storage &storage);  /* [C++11]: noexcept(???) */
    void destruct(deepfw::xml::detail::backend::generic_storage &storage); /* [C++11]: noexcept */
    void copy_construct(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source);
    void copy_assign(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source);
    void move_construct(deepfw::xml::detail::backend::generic_storage &target, deepfw::xml::detail::backend::generic_storage &source);
    void construct_ref(deepfw::xml::detail::backend::generic_storage &target, deepfw::xml::detail::backend::generic_storage &source);

    bool construct_from_file(deepfw::xml::detail::backend::generic_storage &storage, const std::string &file);
    bool construct_from_buffer(deepfw::xml::detail::backend::generic_storage &storage, const char *buffer, std::size_t buffer_size);

    bool get_root_element(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source);

    deepfw::xml::detail::backend::libxml2::backend &ctx_;
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

inline deepfw::xml::detail::backend::libxml2::document_handler::document_handler(deepfw::xml::detail::backend::libxml2::backend &ctx)
    : ctx_(ctx)
{
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::construct(deepfw::xml::detail::backend::generic_storage &storage)
{
    storage.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::document);
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::destruct(deepfw::xml::detail::backend::generic_storage &storage)
{
    deepfw::xml::detail::backend::libxml2::backend_data &data = storage.as<deepfw::xml::detail::backend::libxml2::backend_data>();

    xmlDoc *doc = data.document_;
    deepfw::xml::detail::backend::libxml2::shared_data *shr = data.shared_;

    data.shared_ = DEEPFW_NULLPTR;
    data.document_ = DEEPFW_NULLPTR;

    storage.deactivate<deepfw::xml::detail::backend::libxml2::backend_data>();

    if(shr != DEEPFW_NULLPTR) {
        if(shr->is_adopted())
            return;

        if(shr->deref() > 0)
            return;

        delete shr;
    }

    if(doc != DEEPFW_NULLPTR)
        xmlFreeDoc(doc);
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::copy_construct(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source)
{
    deepfw::xml::detail::backend::libxml2::backend_data &target_data = target.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::document);
    const deepfw::xml::detail::backend::libxml2::backend_data &source_data = source.as<deepfw::xml::detail::backend::libxml2::backend_data>();

    if(source_data.document_ != DEEPFW_NULLPTR) {
        target_data.document_ = xmlCopyDoc(source_data.document_, 1);

        if(target_data.document_ == DEEPFW_NULLPTR) {
            /* FIXME: set error */
        }
    }
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::copy_assign(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::move_construct(deepfw::xml::detail::backend::generic_storage &target, deepfw::xml::detail::backend::generic_storage &source)
{
    using std::swap;

    deepfw::xml::detail::backend::libxml2::backend_data &target_data = target.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::document);
    deepfw::xml::detail::backend::libxml2::backend_data &source_data = source.as<deepfw::xml::detail::backend::libxml2::backend_data>();

    swap(target_data.shared_, source_data.shared_);
    swap(target_data.document_, source_data.document_);
}

inline void deepfw::xml::detail::backend::libxml2::document_handler::construct_ref(deepfw::xml::detail::backend::generic_storage &target, deepfw::xml::detail::backend::generic_storage &source)
{
    deepfw::xml::detail::backend::libxml2::backend_data &target_data = target.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::document);
    deepfw::xml::detail::backend::libxml2::backend_data &source_data = source.as<deepfw::xml::detail::backend::libxml2::backend_data>();

    if(source_data.shared_ == DEEPFW_NULLPTR)
        source_data.shared_ = new deepfw::xml::detail::backend::libxml2::shared_data;

    target_data.shared_ = source_data.shared_;
    target_data.document_ = source_data.document_;

    if(!target_data.shared_->is_adopted())
        target_data.shared_->ref();
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::construct_from_file(deepfw::xml::detail::backend::generic_storage &storage, const std::string &file)
{
    xmlDocPtr doc = xmlReadFile(file.c_str(), DEEPFW_NULLPTR, 0);

    if(doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return false;
    }

    storage.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::document).document_ = doc;

    return true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::construct_from_buffer(deepfw::xml::detail::backend::generic_storage &storage, const char *buffer, std::size_t buffer_size)
{
    /* FIXME: integer overflow */
    xmlDocPtr doc = xmlReadMemory(buffer, static_cast<int>(buffer_size), DEEPFW_NULLPTR, DEEPFW_NULLPTR, 0);

    if(doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return false;
    }

    storage.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::document).document_ = doc;

    return true;
}

inline bool deepfw::xml::detail::backend::libxml2::document_handler::get_root_element(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source)
{
    const deepfw::xml::detail::backend::libxml2::backend_data &doc_data = source.as<deepfw::xml::detail::backend::libxml2::backend_data>();

    xmlNodePtr ptr = xmlDocGetRootElement(doc_data.document_);

    if(ptr == DEEPFW_NULLPTR)
        return false;

    this->ctx_.get_element_handler().adopt(target, ptr);

    return true;
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_DOCUMENT_HANDLER_HPP_INCLUDED */
