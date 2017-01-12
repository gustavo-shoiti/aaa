#include "deepframework/xml/document.hpp"

#include <libxml/parser.h>

#include <limits>

/* FIXME: must call xmlInitParser() and xmlCleanupParser() */

struct deepframework::xml::document::impl : xmlDoc {};

deepframework::xml::document::document()
    : m_impl(0)
{
}

deepframework::xml::document::~document()
{
    if(m_impl != 0)
        xmlFreeDoc(m_impl);
}

deepframework::xml::document deepframework::xml::load_document(const std::string &file_name)
{
    xmlDoc * const doc = xmlReadFile(file_name.c_str(), 0, 0);

    if(doc == 0) {
        /* FIXME: set error */
    }

    deepframework::xml::document d;

    d.m_impl = static_cast<deepframework::xml::document::impl *>(doc);

    return d;
}

deepframework::xml::document deepframework::xml::load_document(const char *buffer, std::size_t buffer_size)
{
    int size;

    if(buffer_size > std::numeric_limits<int>::max())
        size = std::numeric_limits<int>::max();
    else
        size = static_cast<int>(buffer_size);

    xmlDoc * const doc = xmlReadMemory(buffer, size, 0, 0, 0);

    if(doc == 0) {
        /* FIXME: set error */
    }

    deepframework::xml::document d;

    d.m_impl = static_cast<deepframework::xml::document::impl *>(doc);

    return d;
}
