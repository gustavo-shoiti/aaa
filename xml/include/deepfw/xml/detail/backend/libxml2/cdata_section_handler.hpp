#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_CDATA_SECTION_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_CDATA_SECTION_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

#include "deepfw/core/reference_wrapper.hpp"

#include <string>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

class DEEPFW_XMLLIBRARY_PRIVATE cdata_section_handler
{
public:
    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &contents);
    void destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage); /* [C++11]: noexcept */
    void copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void move_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::backend_data_helper source);
    void shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);

    void adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node);
    std::string get_contents(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage);

private:
    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node);
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &contents)
{
    /* FIXME: criar uma função segura para executar o cast do xmlChar */
    /* FIXME: integer overflow */
    xmlNode * const node = xmlNewCDataBlock(DEEPFW_NULLPTR, reinterpret_cast<const xmlChar *>(contents.data()), static_cast<int>(contents.size()));

    if(node == DEEPFW_NULLPTR) {
        /* FIXME: set error */
    }

    this->construct(storage, node);
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage)
{
    if(storage->deref() == 0) {
        if(storage->node_ != DEEPFW_NULLPTR && !storage->is_foreign()) {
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

        storage->node_ = DEEPFW_NULLPTR;
    }

    storage.destruct();
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                         deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    xmlNode *node = DEEPFW_NULLPTR;

    if(source->node_ != DEEPFW_NULLPTR) {
        node = xmlCopyNode(source->node_, 1);

        if(node == DEEPFW_NULLPTR) {
            /* FIXME: set error */
        }
    }

    this->construct(target, node);
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                      deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::move_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                         deepfw::xml::detail::backend::libxml2::backend_data_helper source)
{
    target.construct(deepfw::xml::detail::backend::libxml2::move_backend_data_t(), deepfw::core::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                           deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    target.construct(deepfw::core::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node)
{
    this->construct(storage, node);
    storage->make_foreign();
}

inline std::string deepfw::xml::detail::backend::libxml2::cdata_section_handler::get_contents(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage)
{
    if(storage->node_ != DEEPFW_NULLPTR) {
        xmlChar *p = xmlNodeGetContent(storage->node_); /* FIXME: utilizar RAII para executar o xmlFree no valor retornado */

        if(p != DEEPFW_NULLPTR) {
            std::string str(reinterpret_cast<char *>(p)); /* FIXME: criar uma função segura para executar o cast do xmlChar */

            xmlFree(p);

            return str;
        }
    }

    return std::string();
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node)
{
    storage.construct(deepfw::xml::node_type::cdata_section);
    storage->node_ = node;
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_CDATA_SECTION_HANDLER_HPP_INCLUDED */
