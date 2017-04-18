#ifndef __DEEPFW_XML_DOCUMENT_HPP_INCLUDED
#define __DEEPFW_XML_DOCUMENT_HPP_INCLUDED

#include "deepfw/xml/node.hpp"
#include "deepfw/xml/detail/config.hpp"

namespace deepfw {
namespace xml {

class document;

DEEPFW_XMLLIBRARY_PUBLIC deepfw::xml::document load_document(const std::string &file_name);
DEEPFW_XMLLIBRARY_PUBLIC deepfw::xml::document load_document(const char *buffer, std::size_t buffer_size);
DEEPFW_XMLLIBRARY_PUBLIC bool save_document(const deepfw::xml::document &doc, const std::string &file_name);

/* [C++11]: make deepfw::xml::document final */
class DEEPFW_XMLLIBRARY_PUBLIC document : public deepfw::xml::node
{
public:
    document();
    ~document();

private:
    friend document deepfw::xml::load_document(const std::string &);
    friend document deepfw::xml::load_document(const char *, std::size_t);
    friend bool deepfw::xml::save_document(const document &, const std::string &);
};

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DOCUMENT_HPP_INCLUDED */
