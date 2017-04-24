#include "deepfw/xml/detail/backend/libxml2/backend_impl.hpp"

#include <libxml/tree.h>

/* FIXME: Utilizar xmlInitParser() e xmlCleanupParser() para evitar memory leak */

deepfw::xml::detail::backend::libxml2::backend_impl::backend_impl()
{
}

deepfw::xml::detail::backend::libxml2::backend_impl::~backend_impl()
{
}

void deepfw::xml::detail::backend::libxml2::backend_impl::construct(deepfw::xml::detail::backend::document_storage &storage)
{
    storage.activate<xmlDocPtr>(static_cast<xmlDocPtr>(DEEPFW_NULLPTR)); /* TODO: emular o std::nullptr_t e remover este static_cast */
}

bool deepfw::xml::detail::backend::libxml2::backend_impl::construct(deepfw::xml::detail::backend::document_storage &storage, const std::string &file_name)
{
    xmlDocPtr doc = xmlReadFile(file_name.c_str(), DEEPFW_NULLPTR, 0);

    if(doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return false;
    }

    storage.activate<xmlDocPtr>(doc);

    return true;
}

bool deepfw::xml::detail::backend::libxml2::backend_impl::construct(deepfw::xml::detail::backend::document_storage &storage, const char *buffer, std::size_t buffer_size)
{
    /* FIXME: integer overflow */
    xmlDocPtr doc = xmlReadMemory(buffer, static_cast<int>(buffer_size), DEEPFW_NULLPTR, DEEPFW_NULLPTR, 0);

    if(doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
        return false;
    }

    storage.activate<xmlDocPtr>(doc);

    return true;
}

void deepfw::xml::detail::backend::libxml2::backend_impl::destruct(deepfw::xml::detail::backend::document_storage &storage)
{
    xmlDocPtr &doc = storage.as<xmlDocPtr>();

    if(doc != DEEPFW_NULLPTR) {
        xmlFreeDoc(doc);
        doc = DEEPFW_NULLPTR;
    }

    storage.deactivate<xmlDocPtr>();
}

void deepfw::xml::detail::backend::libxml2::backend_impl::copy_construct(deepfw::xml::detail::backend::document_storage &target, const deepfw::xml::detail::backend::document_storage &source)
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

void deepfw::xml::detail::backend::libxml2::backend_impl::copy_assign(deepfw::xml::detail::backend::document_storage &target, const deepfw::xml::detail::backend::document_storage &source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

void deepfw::xml::detail::backend::libxml2::backend_impl::move_construct(deepfw::xml::detail::backend::document_storage &target, deepfw::xml::detail::backend::document_storage &source)
{
    using std::swap;

    xmlDocPtr &target_doc = target.activate<xmlDocPtr>(static_cast<xmlDocPtr>(DEEPFW_NULLPTR)); /* TODO: emular o std::nullptr_t e remover este static_cast */
    xmlDocPtr &source_doc = source.as<xmlDocPtr>();

    swap(target_doc, source_doc);
}

bool deepfw::xml::detail::backend::libxml2::backend_impl::get_root_element(deepfw::xml::detail::backend::element_storage &es, const deepfw::xml::detail::backend::document_storage &ds)
{
    const xmlDocPtr &doc = ds.as<xmlDocPtr>();

    if(doc == DEEPFW_NULLPTR)
        return false;

    xmlNodePtr node = xmlDocGetRootElement(doc);

    if(node == DEEPFW_NULLPTR)
        return false;

    es.activate<xmlNodePtr>(node);

    return true;
}

void deepfw::xml::detail::backend::libxml2::backend_impl::construct(deepfw::xml::detail::backend::element_storage &storage, const std::string &name)
{
    xmlNodePtr element_ptr = xmlNewNode(DEEPFW_NULLPTR, reinterpret_cast<const xmlChar *>(name.c_str())); /* FIXME: criar uma função segura para executar o cast do xmlChar */

    if(element_ptr == DEEPFW_NULLPTR) {
        /* FIXME: error */
    }

    storage.activate<xmlNodePtr>(element_ptr);
}

void deepfw::xml::detail::backend::libxml2::backend_impl::destruct(deepfw::xml::detail::backend::element_storage &storage)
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
        element_node = DEEPFW_NULLPTR;
    }

    storage.deactivate<xmlNodePtr>();
}

void deepfw::xml::detail::backend::libxml2::backend_impl::copy_construct(deepfw::xml::detail::backend::element_storage &target, const deepfw::xml::detail::backend::element_storage &source)
{
    xmlNodePtr new_node = xmlCopyNode(source.as<const xmlNodePtr>(), 1);

    if(new_node == DEEPFW_NULLPTR) {
        /* FIXME: error */
    }

    target.activate<xmlNodePtr>(new_node);
}

void deepfw::xml::detail::backend::libxml2::backend_impl::copy_assign(deepfw::xml::detail::backend::element_storage &target, const deepfw::xml::detail::backend::element_storage &source)
{
    this->destruct(target);
    this->copy_construct(target, source);
}

void deepfw::xml::detail::backend::libxml2::backend_impl::move_construct(deepfw::xml::detail::backend::element_storage &target, deepfw::xml::detail::backend::element_storage &source)
{
    using std::swap;

    xmlNodePtr &target_node = target.activate<xmlNodePtr>(static_cast<xmlNodePtr>(DEEPFW_NULLPTR)); /* TODO: emular o std::nullptr_t e remover este static_cast */
    xmlNodePtr &source_node = source.as<xmlNodePtr>();

    swap(target_node, source_node);
}

std::string deepfw::xml::detail::backend::libxml2::backend_impl::get_name(const deepfw::xml::detail::backend::element_storage &storage)
{
    return std::string(reinterpret_cast<const char *>(storage.as<xmlNodePtr>()->name)); /* FIXME: criar uma função segura para executar o cast do xmlChar */
}
