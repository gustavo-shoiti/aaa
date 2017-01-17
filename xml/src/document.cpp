#include "deepframework/xml/document.hpp"

#include <limits>

deepframework::xml::document::document()
{
}

deepframework::xml::document::document(const deepframework::xml::document &other)
    : deepframework::xml::node(other)
{
}

deepframework::xml::document::~document()
{
}

deepframework::xml::document::document(xmlDoc *ptr)
    : deepframework::xml::node(reinterpret_cast<xmlNode *>(ptr))
{
}

deepframework::xml::document deepframework::xml::load_document(const std::string &file_name)
{
    xmlDoc * const doc = xmlReadFile(file_name.c_str(), DEEPFW_NULLPTR, 0);

    if(doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
    }

    return deepframework::xml::document(doc);
}

deepframework::xml::document deepframework::xml::load_document(const char *buffer, std::size_t buffer_size)
{
    int size;

    if(buffer_size > std::numeric_limits<int>::max())
        size = std::numeric_limits<int>::max();
    else
        size = static_cast<int>(buffer_size);

    xmlDoc * const doc = xmlReadMemory(buffer, size, DEEPFW_NULLPTR, DEEPFW_NULLPTR, 0);

    if(doc == DEEPFW_NULLPTR) {
        /* FIXME: set error */
    }

    return deepframework::xml::document(doc);
}
