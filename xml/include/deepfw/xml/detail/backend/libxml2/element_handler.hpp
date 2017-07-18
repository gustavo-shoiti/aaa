#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

#include "deepfw/core/reference_wrapper.hpp"

#include <libxml/tree.h>

#include <string>
#include <vector>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

class DEEPFW_XMLLIBRARY_PRIVATE element_handler
{
public:
    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &name);
    void destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage); /* [C++11]: noexcept */
    void copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);
    void move_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::backend_data_helper source);
    void shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source);

    void adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node);
    std::string get_name(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage);
    void set_attribute(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &name, const std::string &value);
    void unset_attribute(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &name);
    bool get_attribute_value(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage, const std::string &name, std::string *value);
    std::vector<std::pair<std::string, std::string> > get_attributes(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage);
    void append_child(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, deepfw::xml::detail::backend::libxml2::backend_data_helper child);

private:
    void construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node);
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

inline void deepfw::xml::detail::backend::libxml2::element_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &name)
{
    xmlNode * const node = xmlNewNode(DEEPFW_NULLPTR, reinterpret_cast<const xmlChar *>(name.c_str())); /* FIXME: criar uma função segura para executar o cast do xmlChar */

    if(node == DEEPFW_NULLPTR) {
        /* FIXME: set error */
    }

    this->construct(storage, node);
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage)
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

inline void deepfw::xml::detail::backend::libxml2::element_handler::copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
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

inline void deepfw::xml::detail::backend::libxml2::element_handler::copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::move_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                   deepfw::xml::detail::backend::libxml2::backend_data_helper source)
{
    target.construct(deepfw::xml::detail::backend::libxml2::move_backend_data_t(), deepfw::core::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    target.construct(deepfw::core::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node)
{
    this->construct(storage, node);
    storage->make_foreign();
}

inline std::string deepfw::xml::detail::backend::libxml2::element_handler::get_name(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage)
{
    if(storage->node_->name == DEEPFW_NULLPTR) {
        /* FIXME: set error */
    }

    return reinterpret_cast<const char *>(storage->node_->name); /* TODO: criar função para executar o typecast do xmlChar */
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::set_attribute(deepfw::xml::detail::backend::libxml2::backend_data_helper storage,
                                                                                  const std::string &name,
                                                                                  const std::string &value)
{
    /* TODO: criar função para executar o typecast do xmlChar */
    if(xmlSetNsProp(storage->node_,
                    DEEPFW_NULLPTR,
                    reinterpret_cast<const xmlChar *>(name.c_str()),
                    reinterpret_cast<const xmlChar *>(value.c_str())) == DEEPFW_NULLPTR)
    {
        /* FIXME: set error */
    }
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::unset_attribute(deepfw::xml::detail::backend::libxml2::backend_data_helper storage,
                                                                                    const std::string &name)
{
    /* TODO: criar função para executar o typecast do xmlChar */
    xmlUnsetProp(storage->node_, reinterpret_cast<const xmlChar *>(name.c_str()));
}

inline bool deepfw::xml::detail::backend::libxml2::element_handler::get_attribute_value(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage,
                                                                                        const std::string &name,
                                                                                        std::string *value)
{
    /* TODO: criar função para executar o typecast do xmlChar */
    xmlAttr * const attr = xmlHasNsProp(storage->node_, reinterpret_cast<const xmlChar *>(name.c_str()), DEEPFW_NULLPTR);

    if(attr == DEEPFW_NULLPTR)
        return false;

    /*
    * A função xmlHasNsProp também obtem os atributos definidos no DTD caso
    * eles não estejam presentes no elemento (quando isso acontecer o tipo
    * do nó retornado será XML_ATTRIBUTE_DECL). Esta verificação é necessária porque,
    * por enquanto, esta função deve retornar somente os atributos declarados no elemento.
    */
    if(attr->type == XML_ATTRIBUTE_DECL)
        return false;

    if(value != DEEPFW_NULLPTR) {
        /* FIXME: em caso de exception o pointeiro de 'contents' não é desalocado */
        xmlChar * const contents = xmlNodeGetContent(reinterpret_cast<xmlNode *>(attr));

        if(contents != DEEPFW_NULLPTR) {
            *value = reinterpret_cast<char *>(contents); /* TODO: criar função para executar o typecast do xmlChar */
            xmlFree(contents);
        }
    }

    return true;
}

inline std::vector<std::pair<std::string, std::string> > deepfw::xml::detail::backend::libxml2::element_handler::get_attributes(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage)
{
    xmlAttr *attr = storage->node_->properties;
    std::vector<std::pair<std::string, std::string> > attributes;

    while(attr != DEEPFW_NULLPTR) {
        /* FIXME: em caso de exception o pointeiro de 'contents' não é desalocado */
        xmlChar * const contents = xmlNodeGetContent(reinterpret_cast<xmlNode *>(attr));

        if(contents != DEEPFW_NULLPTR) {
            /* TODO: criar função para executar o typecast do xmlChar */
            attributes.push_back(std::make_pair<std::string, std::string>(reinterpret_cast<const char *>(attr->name),
                                                                          reinterpret_cast<const char *>(contents)));
            xmlFree(contents);
        }

        attr = attr->next;
    }

    return attributes;
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::append_child(deepfw::xml::detail::backend::libxml2::backend_data_helper storage,
                                                                                 deepfw::xml::detail::backend::libxml2::backend_data_helper child)
{
    if(child->node_ == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return;
    }

    if(storage->node_ == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return;
    }

    xmlNode *inserted_node = xmlAddChild(storage->node_, child->node_);

    if(inserted_node != DEEPFW_NULLPTR) {
        child->node_ = inserted_node;
        child->make_foreign();
    } else {
        /* FIXME: set error */
    }
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node)
{
    storage.construct(deepfw::xml::node_type::element);
    storage->node_ = node;
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED */
