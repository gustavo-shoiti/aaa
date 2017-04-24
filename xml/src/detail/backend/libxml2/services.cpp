#include "deepfw/xml/detail/backend/libxml2/services.hpp"

#include <libxml/tree.h>

//#include <algorithm> /* [C++11]: #include <utility> (for std::swap) */

/* FIXME: Utilizar xmlInitParser() e xmlCleanupParser() para evitar memory leak */

/*** Document Service ***/
deepfw::xml::detail::backend::libxml2::document_service::document_service()
{
}

deepfw::xml::detail::backend::libxml2::document_service::~document_service()
{
}

void deepfw::xml::detail::backend::libxml2::document_service::construct(deepfw::xml::detail::node_storage &storage)
{
    storage.activate<xmlDocPtr>(static_cast<xmlDocPtr>(DEEPFW_NULLPTR)); /* TODO: emular o std::nullptr_t e remover este static_cast */
}

void deepfw::xml::detail::backend::libxml2::document_service::destruct(deepfw::xml::detail::node_storage &storage)
{
    xmlDocPtr &doc = storage.as<xmlDocPtr>();

    if(doc != DEEPFW_NULLPTR) {
        xmlFreeDoc(doc);
        doc = DEEPFW_NULLPTR;
    }

    storage.deactivate<xmlDocPtr>();
}

void deepfw::xml::detail::backend::libxml2::document_service::copy_construct(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source)
{
    xmlDocPtr &target_doc = target.activate<xmlDocPtr>(static_cast<xmlDocPtr>(DEEPFW_NULLPTR)); /* TODO: emular o std::nullptr_t e remover este static_cast */
    const xmlDocPtr &source_doc = source.as<xmlDocPtr>();

    if(source_doc != DEEPFW_NULLPTR) {
        target_doc = xmlCopyDoc(source_doc, 1);

        if(target_doc == DEEPFW_NULLPTR) {
            /* FIXME: set error */
            return;
        }
    }
}

void deepfw::xml::detail::backend::libxml2::document_service::copy_assign(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

//void deepfw::xml::detail::backend::libxml2::document_service::move_construct(deepfw::xml::detail::node_storage &target, deepfw::xml::detail::node_storage &source)
//{
//    using std::swap;
//
//    xmlDocPtr &target_doc = target.activate<xmlDocPtr>(static_cast<xmlDocPtr>(DEEPFW_NULLPTR)); /* TODO: emular o std::nullptr_t e remover este static_cast */
//    xmlDocPtr &source_doc = source.as<xmlDocPtr>();
//
//    swap(target_doc, source_doc);
//}

std::string deepfw::xml::detail::backend::libxml2::document_service::get_node_name(const deepfw::xml::detail::node_storage &) const
{
    return "#document";
}

std::string deepfw::xml::detail::backend::libxml2::document_service::get_node_value(const deepfw::xml::detail::node_storage &) const
{
    return std::string();
}

bool deepfw::xml::detail::backend::libxml2::document_service::load_from_file(deepfw::xml::detail::node_storage &target, const std::string &file)
{
    xmlDocPtr loaded_doc = xmlReadFile(file.c_str(), DEEPFW_NULLPTR, 0);

    if(loaded_doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return false;
    }

    this->destruct(target);

    target.activate<xmlDocPtr>(loaded_doc);

    return true;
}

bool deepfw::xml::detail::backend::libxml2::document_service::load_from_buffer(deepfw::xml::detail::node_storage &target, const char *buffer, std::size_t buffer_size)
{
    /* FIXME: integer overflow */
    xmlDocPtr loaded_doc = xmlReadMemory(buffer, static_cast<int>(buffer_size), DEEPFW_NULLPTR, DEEPFW_NULLPTR, 0);

    if(loaded_doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return false;
    }

    this->destruct(target);

    target.activate<xmlDocPtr>(loaded_doc);

    return true;
}

/*** Element Service ***/
deepfw::xml::detail::backend::libxml2::element_service::element_service()
{
}

deepfw::xml::detail::backend::libxml2::element_service::~element_service()
{
}

void deepfw::xml::detail::backend::libxml2::element_service::construct(deepfw::xml::detail::node_storage &storage, const std::string &name)
{
    xmlNodePtr element_ptr = xmlNewNode(DEEPFW_NULLPTR, reinterpret_cast<const xmlChar *>(name.c_str())); /* FIXME: criar uma função segura para executar o cast do xmlChar */

    if(element_ptr == DEEPFW_NULLPTR) {
        /* FIXME: error */
    }

    storage.activate<xmlNodePtr>(element_ptr);
}

void deepfw::xml::detail::backend::libxml2::element_service::destruct(deepfw::xml::detail::node_storage &storage)
{
    /*
    * FIXME: Ao utilizar a xmlFreeNode() todos os nós filhos também são excluidos
    *        e isso vai causar falha de segmentação ou corrupção de memória quando
    *        chegar o momento de destruir os outros nós.
    *
    * xmlAddChild()...
    */
    xmlNodePtr &element_node = storage.as<xmlNodePtr>();

    if(element_node != DEEPFW_NULLPTR) {
        xmlUnlinkNode(element_node);
        xmlFreeNode(element_node);
    }

    storage.deactivate<xmlNodePtr>();
}

void deepfw::xml::detail::backend::libxml2::element_service::copy_construct(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source)
{
    xmlNodePtr new_node = xmlCopyNode(source.as<const xmlNodePtr>(), 1);

    if(new_node == DEEPFW_NULLPTR) {
        /* TODO: error */
    }

    target.activate<xmlNodePtr>(new_node);
}

void deepfw::xml::detail::backend::libxml2::element_service::copy_assign(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

std::string deepfw::xml::detail::backend::libxml2::element_service::get_node_name(const deepfw::xml::detail::node_storage &storage) const
{
    return std::string(reinterpret_cast<const char *>(storage.as<xmlNodePtr>()->name)); /* FIXME: criar uma função segura para executar o cast do xmlChar */
}

std::string deepfw::xml::detail::backend::libxml2::element_service::get_node_value(const deepfw::xml::detail::node_storage &) const
{
    return std::string();
}

////std::string deepframework::xml::node::value() const
////{
////    switch(m_node->type) {
////    case XML_ATTRIBUTE_NODE:
////    case XML_TEXT_NODE:
////    case XML_CDATA_SECTION_NODE:
////    case XML_PI_NODE:
////    case XML_COMMENT_NODE:
////        return std::string(reinterpret_cast<const char *>(xmlNodeGetContent(m_node)));
////
////    case XML_ELEMENT_NODE:
////    case XML_ENTITY_REF_NODE:
////    case XML_ENTITY_NODE:
////    case XML_DOCUMENT_NODE:
////    case XML_DOCUMENT_TYPE_NODE:
////    case XML_DOCUMENT_FRAG_NODE:
////    case XML_NOTATION_NODE:
////    case XML_HTML_DOCUMENT_NODE:
////    case XML_DTD_NODE:
////    case XML_ELEMENT_DECL:
////    case XML_ATTRIBUTE_DECL:
////    case XML_ENTITY_DECL:
////    case XML_NAMESPACE_DECL:
////    case XML_XINCLUDE_START:
////    case XML_XINCLUDE_END:
////
////#ifdef LIBXML_DOCB_ENABLED
////    case XML_DOCB_DOCUMENT_NODE:
////#endif
////        break;
////    }
////
////    return std::string();
////}
