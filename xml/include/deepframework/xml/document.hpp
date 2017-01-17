#ifndef __DEEPFRAMEWORK_XML_DOCUMENT_HPP_INCLUDED
#define __DEEPFRAMEWORK_XML_DOCUMENT_HPP_INCLUDED

#include "deepframework/xml/node.hpp"
#include "deepframework/xml/detail/config.hpp"

#include <string>
#include <iterator>

namespace deepframework {
namespace xml {

class document;

DEEPFW_XMLMODULE_PUBLIC deepframework::xml::document load_document(const std::string &file_name);
DEEPFW_XMLMODULE_PUBLIC deepframework::xml::document load_document(const char *buffer, std::size_t buffer_size);

class DEEPFW_XMLMODULE_PUBLIC document : public deepframework::xml::node
{
public:
    document();
    document(const document &other); /* FIXME: APAGAR O CONSTRUTOR DE CÓPIA */
    ~document();

#if defined(DEEPFW_CXXFEATURE_RVALUEREF)
    document(document &&other);
    document &operator=(document &&other);
#endif

private:
    friend document deepframework::xml::load_document(const std::string &);
    friend document deepframework::xml::load_document(const char *, std::size_t);

    explicit document(xmlDoc *ptr);
};

} /* xml */
} /* deepframework */

#endif /* __DEEPFRAMEWORK_XML_DOCUMENT_HPP_INCLUDED */
