#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/generic_storage.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

#include <libxml/tree.h>

#include <string>
#include <algorithm> /* [C++11]: incluir <utility> para o std::swap */

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

struct DEEPFW_XMLLIBRARY_PRIVATE element_handler
{
    void construct(deepfw::xml::detail::backend::generic_storage &storage, const std::string &name);
    void destruct(deepfw::xml::detail::backend::generic_storage &storage); /* [C++11]: noexcept */
    void copy_construct(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source);
    void copy_assign(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source);
    void move_construct(deepfw::xml::detail::backend::generic_storage &target, deepfw::xml::detail::backend::generic_storage &source);
    void construct_ref(deepfw::xml::detail::backend::generic_storage &target, deepfw::xml::detail::backend::generic_storage &source);

    void adopt(deepfw::xml::detail::backend::generic_storage &storage, xmlNode *node);
    std::string get_name(const deepfw::xml::detail::backend::generic_storage &storage);
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

inline void deepfw::xml::detail::backend::libxml2::element_handler::construct(deepfw::xml::detail::backend::generic_storage &storage, const std::string &name)
{
    xmlNodePtr ptr = xmlNewNode(DEEPFW_NULLPTR, reinterpret_cast<const xmlChar *>(name.c_str())); /* FIXME: criar uma função segura para executar o cast do xmlChar */

    if(ptr == DEEPFW_NULLPTR) {
        /* FIXME: set error */
    }

    storage.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::element).node_ = ptr;
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::destruct(deepfw::xml::detail::backend::generic_storage &storage)
{
    deepfw::xml::detail::backend::libxml2::backend_data &data = storage.as<deepfw::xml::detail::backend::libxml2::backend_data>();

    xmlNode *node = data.node_;
    deepfw::xml::detail::backend::libxml2::shared_data *shr = data.shared_;

    data.node_ = DEEPFW_NULLPTR;
    data.shared_ = DEEPFW_NULLPTR;

    storage.deactivate<deepfw::xml::detail::backend::libxml2::backend_data>();

    if(shr != DEEPFW_NULLPTR) {
        if(shr->is_adopted())
            return;

        if(shr->deref() > 0)
            return;

        delete shr;
    }

    if(node != DEEPFW_NULLPTR) {
        /*
        * FIXME: Ao utilizar a xmlFreeNode() todos os nós filhos também são excluidos
        *        e isso vai causar falha de segmentação ou corrupção de memória quando
        *        chegar o momento de destruir os outros nós.
        *
        * xmlAddChild()...
        */
        xmlUnlinkNode(node);
        xmlFreeNode(node);
    }
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::copy_construct(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source)
{
    deepfw::xml::detail::backend::libxml2::backend_data &target_data = target.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::element);
    const deepfw::xml::detail::backend::libxml2::backend_data &source_data = source.as<deepfw::xml::detail::backend::libxml2::backend_data>();

    if(source_data.node_ != DEEPFW_NULLPTR) {
        target_data.node_ = xmlCopyNode(source_data.node_, 1);

        if(target_data.node_ == DEEPFW_NULLPTR) {
            /* FIXME: set error */
        }
    }
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::copy_assign(deepfw::xml::detail::backend::generic_storage &target, const deepfw::xml::detail::backend::generic_storage &source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::move_construct(deepfw::xml::detail::backend::generic_storage &target, deepfw::xml::detail::backend::generic_storage &source)
{
    using std::swap;

    deepfw::xml::detail::backend::libxml2::backend_data &target_data = target.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::element);
    deepfw::xml::detail::backend::libxml2::backend_data &source_data = source.as<deepfw::xml::detail::backend::libxml2::backend_data>();

    swap(target_data.shared_, source_data.shared_);
    swap(target_data.node_, source_data.node_);
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::construct_ref(deepfw::xml::detail::backend::generic_storage &target, deepfw::xml::detail::backend::generic_storage &source)
{
    deepfw::xml::detail::backend::libxml2::backend_data &target_data = target.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::element);
    deepfw::xml::detail::backend::libxml2::backend_data &source_data = source.as<deepfw::xml::detail::backend::libxml2::backend_data>();

    if(source_data.shared_ == DEEPFW_NULLPTR)
        source_data.shared_ = new deepfw::xml::detail::backend::libxml2::shared_data;

    target_data.shared_ = source_data.shared_;
    target_data.node_ = source_data.node_;

    if(!target_data.shared_->is_adopted())
        target_data.shared_->ref();
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::adopt(deepfw::xml::detail::backend::generic_storage &storage, xmlNode *node)
{
    deepfw::xml::detail::backend::libxml2::backend_data &data = storage.activate<deepfw::xml::detail::backend::libxml2::backend_data>(deepfw::xml::detail::backend::node_type::element);

    data.node_ = node;
    data.shared_ = deepfw::xml::detail::backend::libxml2::shared_data::get_adopted();
}

inline std::string deepfw::xml::detail::backend::libxml2::element_handler::get_name(const deepfw::xml::detail::backend::generic_storage &storage)
{
    /* TODO: criar função para executar o typecast do xmlChar */
    const char *p = reinterpret_cast<const char *>(storage.as<deepfw::xml::detail::backend::libxml2::backend_data>().node_->name);

    return std::string(p);
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED */
