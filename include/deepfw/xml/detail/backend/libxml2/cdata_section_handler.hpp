#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_CDATA_SECTION_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_CDATA_SECTION_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

#include <string>
#include <functional>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

class backend_impl;

class DEEPBASE_XMLLIBRARY_HIDDEN cdata_section_handler
{
public:
    explicit cdata_section_handler(deepfw::xml::detail::backend::libxml2::backend_impl &ctx) noexcept;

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

inline deepfw::xml::detail::backend::libxml2::cdata_section_handler::cdata_section_handler(deepfw::xml::detail::backend::libxml2::backend_impl &ctx) noexcept
    : ctx_(ctx)
{
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &contents)
{
    /* FIXME: criar uma função segura para executar o cast do xmlChar */
    /* FIXME: integer overflow */
    xmlNode * const node = this->ctx_.get_functions()->xmlNewCDataBlock(nullptr, reinterpret_cast<const xmlChar *>(contents.data()), static_cast<int>(contents.size()));

    if(node == nullptr) {
        /* FIXME: set error */
    }

    this->construct(storage, node);
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage)
{
    if(storage->deref() == 0) {
        if(storage->node_ != nullptr && !storage->is_foreign()) {
            /*
            * FIXME: Ao utilizar a xmlFreeNode() todos os nós filhos também são excluidos
            *        e isso vai causar falha de segmentação ou corrupção de memória quando
            *        chegar o momento de destruir os outros nós.
            *
            * xmlAddChild()...
            */
            this->ctx_.get_functions()->xmlUnlinkNode(storage->node_);
            this->ctx_.get_functions()->xmlFreeNode(storage->node_);
        }

        storage->node_ = nullptr;
    }

    storage.destruct();
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                         deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    xmlNode *node = nullptr;

    if(source->node_ != nullptr) {
        node = this->ctx_.get_functions()->xmlCopyNode(source->node_, 1);

        if(node == nullptr) {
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
    target.construct(deepfw::xml::detail::backend::libxml2::move_backend_data_t(), std::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                           deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    target.construct(std::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::cdata_section_handler::adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node)
{
    this->construct(storage, node);
    storage->make_foreign();
}

inline std::string deepfw::xml::detail::backend::libxml2::cdata_section_handler::get_contents(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage)
{
    if(storage->node_ != nullptr) {
        xmlChar *p = this->ctx_.get_functions()->xmlNodeGetContent(storage->node_); /* FIXME: utilizar RAII para executar o xmlFree no valor retornado */

        if(p != nullptr) {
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
