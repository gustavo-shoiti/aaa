#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_ELEMENT_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

#include <libxml/tree.h>

#include <string>
#include <vector>
#include <functional>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

class backend_impl;

class DEEPBASE_XMLLIBRARY_HIDDEN element_handler
{
public:
    explicit element_handler(deepfw::xml::detail::backend::libxml2::backend_impl &ctx) noexcept;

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
    std::vector<std::pair<std::string, std::string>> get_attributes(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage);
    void append_child(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, deepfw::xml::detail::backend::libxml2::backend_data_helper child);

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

inline deepfw::xml::detail::backend::libxml2::element_handler::element_handler(deepfw::xml::detail::backend::libxml2::backend_impl &ctx) noexcept
    : ctx_(ctx)
{
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::construct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, const std::string &name)
{
    xmlNode * const node = this->ctx_.get_functions()->xmlNewNode(nullptr, reinterpret_cast<const xmlChar *>(name.c_str())); /* FIXME: criar uma função segura para executar o cast do xmlChar */

    if(node == nullptr) {
        /* FIXME: set error */
    }

    this->construct(storage, node);
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::destruct(deepfw::xml::detail::backend::libxml2::backend_data_helper storage)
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

inline void deepfw::xml::detail::backend::libxml2::element_handler::copy_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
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

inline void deepfw::xml::detail::backend::libxml2::element_handler::copy_assign(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::move_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target,
                                                                                   deepfw::xml::detail::backend::libxml2::backend_data_helper source)
{
    target.construct(deepfw::xml::detail::backend::libxml2::move_backend_data_t(), std::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::shared_construct(deepfw::xml::detail::backend::libxml2::backend_data_helper target, deepfw::xml::detail::backend::libxml2::const_backend_data_helper source)
{
    target.construct(std::ref(*source));
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::adopt(deepfw::xml::detail::backend::libxml2::backend_data_helper storage, xmlNode *node)
{
    this->construct(storage, node);
    storage->make_foreign();
}

inline std::string deepfw::xml::detail::backend::libxml2::element_handler::get_name(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage)
{
    if(storage->node_->name == nullptr) {
        /* FIXME: set error */
    }

    return reinterpret_cast<const char *>(storage->node_->name); /* TODO: criar função para executar o typecast do xmlChar */
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::set_attribute(deepfw::xml::detail::backend::libxml2::backend_data_helper storage,
                                                                                  const std::string &name,
                                                                                  const std::string &value)
{
    /* TODO: criar função para executar o typecast do xmlChar */
    if(this->ctx_.get_functions()->xmlSetNsProp(storage->node_,
                                                nullptr,
                                                reinterpret_cast<const xmlChar *>(name.c_str()),
                                                reinterpret_cast<const xmlChar *>(value.c_str())) == nullptr)
    {
        /* FIXME: set error */
    }
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::unset_attribute(deepfw::xml::detail::backend::libxml2::backend_data_helper storage,
                                                                                    const std::string &name)
{
    /* TODO: criar função para executar o typecast do xmlChar */
    this->ctx_.get_functions()->xmlUnsetProp(storage->node_, reinterpret_cast<const xmlChar *>(name.c_str()));
}

inline bool deepfw::xml::detail::backend::libxml2::element_handler::get_attribute_value(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage,
                                                                                        const std::string &name,
                                                                                        std::string *value)
{
    /* TODO: criar função para executar o typecast do xmlChar */
    xmlAttr * const attr = this->ctx_.get_functions()->xmlHasNsProp(storage->node_, reinterpret_cast<const xmlChar *>(name.c_str()), nullptr);

    if(attr == nullptr)
        return false;

    /*
    * A função xmlHasNsProp também obtem os atributos definidos no DTD caso
    * eles não estejam presentes no elemento (quando isso acontecer o tipo
    * do nó retornado será XML_ATTRIBUTE_DECL). Esta verificação é necessária porque,
    * por enquanto, esta função deve retornar somente os atributos declarados no elemento.
    */
    if(attr->type == XML_ATTRIBUTE_DECL)
        return false;

    if(value != nullptr) {
        /* FIXME: em caso de exception o pointeiro de 'contents' não é desalocado */
        xmlChar * const contents = this->ctx_.get_functions()->xmlNodeGetContent(reinterpret_cast<xmlNode *>(attr));

        if(contents != nullptr) {
            *value = reinterpret_cast<char *>(contents); /* TODO: criar função para executar o typecast do xmlChar */
            this->ctx_.get_functions()->xmlFree(contents);
        }
    }

    return true;
}

inline std::vector<std::pair<std::string, std::string>> deepfw::xml::detail::backend::libxml2::element_handler::get_attributes(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage)
{
    xmlAttr *attr = storage->node_->properties;
    std::vector<std::pair<std::string, std::string>> attributes;

    while(attr != nullptr) {
        /* FIXME: em caso de exception o pointeiro de 'contents' não é desalocado */
        xmlChar * const contents = this->ctx_.get_functions()->xmlNodeGetContent(reinterpret_cast<xmlNode *>(attr));

        if(contents != nullptr) {
            /* TODO: criar função para executar o typecast do xmlChar */
            attributes.push_back(std::make_pair<std::string, std::string>(reinterpret_cast<const char *>(attr->name),
                                                                          reinterpret_cast<const char *>(contents)));
            this->ctx_.get_functions()->xmlFree(contents);
        }

        attr = attr->next;
    }

    return attributes;
}

inline void deepfw::xml::detail::backend::libxml2::element_handler::append_child(deepfw::xml::detail::backend::libxml2::backend_data_helper storage,
                                                                                 deepfw::xml::detail::backend::libxml2::backend_data_helper child)
{
    if(child->node_ == nullptr) {
        /* FIXME: set error */
        return;
    }

    if(storage->node_ == nullptr) {
        /* FIXME: set error */
        return;
    }

    xmlNode *inserted_node = this->ctx_.get_functions()->xmlAddChild(storage->node_, child->node_);

    if(inserted_node != nullptr) {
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
