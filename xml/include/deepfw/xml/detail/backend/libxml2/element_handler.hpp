#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

#include <libxml/tree.h>

#include <string>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

class DEEPFW_XMLLIBRARY_PRIVATE element_handler
{
public:
    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage, const std::string &name);
    void destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage); /* [C++11]: noexcept */
    void copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> target, deepfw::xml::detail::backend::libxml2::backend_data_helper<const deepfw::xml::detail::backend_storage &> source);
    void copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> target, deepfw::xml::detail::backend::libxml2::backend_data_helper<const deepfw::xml::detail::backend_storage &> source);
    void shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> target, deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> source);

    void adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage, xmlNode *node);
    std::string get_name(deepfw::xml::detail::backend::libxml2::backend_data_helper<const deepfw::xml::detail::backend_storage &> storage);

private:
    static deepfw::xml::detail::backend::libxml2::backend_data shared_static_data_;

    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage);
    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage, xmlNode *node);
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

inline void deepfw::xml::detail::backend::libxml2::element_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage, const std::string &name)
{
    xmlNode *node = xmlNewNode(DEEPFW_NULLPTR, reinterpret_cast<const xmlChar *>(name.c_str())); /* FIXME: criar uma função segura para executar o cast do xmlChar */

    if(node != DEEPFW_NULLPTR) {
        this->construct(storage, node);
    } else {
        this->construct(storage);
        /* FIXME: set error */
    }
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage)
{
    if(storage == &deepfw::xml::detail::backend::libxml2::element_handler::shared_static_data_)
        return;

    if(storage->deref() == 0) {
        if(storage->node_ != DEEPFW_NULLPTR && !storage->foreign_) {
            /*
            * FIXME: Ao utilizar a xmlFreeNode() todos os nós filhos também são excluidos
            *        e isso vai causar falha de segmentação ou corrupção de memória quando
            *        chegar o momento de destruir os outros nós.
            *
            * xmlAddChild()...
            */
            xmlUnlinkNode(storage->node_);
            xmlFreeNode(storage->node_);
        }

        delete storage.get();
    }

    storage = &deepfw::xml::detail::backend::libxml2::element_handler::shared_static_data_;
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> target, deepfw::xml::detail::backend::libxml2::backend_data_helper<const deepfw::xml::detail::backend_storage &> source)
{
    if(source == &deepfw::xml::detail::backend::libxml2::element_handler::shared_static_data_) {
        target = &deepfw::xml::detail::backend::libxml2::element_handler::shared_static_data_;
    } else {
        xmlNode * const node = xmlCopyNode(source->node_, 1);

        if(node != DEEPFW_NULLPTR) {
            this->construct(target, node);
        } else {
            this->construct(target);
            /* FIXME: set error */
        }
    }
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> target, deepfw::xml::detail::backend::libxml2::backend_data_helper<const deepfw::xml::detail::backend_storage &> source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> target, deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> source)
{
    target = source.get();

    if(target != &deepfw::xml::detail::backend::libxml2::element_handler::shared_static_data_)
        target->ref();
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage, xmlNode *node)
{
    this->construct(storage, node);
    storage->foreign_ = true;
}

inline std::string deepfw::xml::detail::backend::libxml2::element_handler::get_name(deepfw::xml::detail::backend::libxml2::backend_data_helper<const deepfw::xml::detail::backend_storage &> storage)
{
    if(storage->node_->name == DEEPFW_NULLPTR) {
        /* FIXME: set error */
    }

    return reinterpret_cast<const char *>(storage->node_->name); /* TODO: criar função para executar o typecast do xmlChar */
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage)
{
    storage = &deepfw::xml::detail::backend::libxml2::element_handler::shared_static_data_;
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper<deepfw::xml::detail::backend_storage &> storage, xmlNode *node)
{
    storage = new deepfw::xml::detail::backend::libxml2::backend_data(deepfw::xml::detail::backend::node_type::element);
    storage->node_ = node;
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED */
