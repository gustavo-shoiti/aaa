#ifndef __DEEPFW_XML_DOCUMENT_HPP_INCLUDED
#define __DEEPFW_XML_DOCUMENT_HPP_INCLUDED

#include "deepfw/xml/node.hpp"
#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/generic_storage.hpp"

namespace deepfw {
namespace xml {

class document;
class element;

DEEPFW_XMLLIBRARY_PUBLIC deepfw::xml::document load_document(const std::string &file_name);
DEEPFW_XMLLIBRARY_PUBLIC deepfw::xml::document load_document(const char *buffer, std::size_t buffer_size);
DEEPFW_XMLLIBRARY_PUBLIC bool save_document(const deepfw::xml::document &doc, const std::string &file_name);

class DEEPFW_XMLLIBRARY_PUBLIC document /* [C++11]: final */ : public deepfw::xml::node
{
public:
    document();
    document(const document &other);
    ~document();

    std::string name() const; /* [C++11]: override */
    std::string value() const; /* [C++11]: override */

    deepfw::xml::element *get_root_element();
    const deepfw::xml::element *get_root_element() const;

    document &operator=(const document &other);

private:
    friend document deepfw::xml::load_document(const std::string &);
    friend document deepfw::xml::load_document(const char *, std::size_t);
    friend bool deepfw::xml::save_document(const document &, const std::string &);

    document(deepfw::xml::detail::backend::backend_base &b, deepfw::xml::detail::backend::document_storage &s);

    mutable deepfw::xml::element *root_element_;
    deepfw::xml::detail::backend::document_storage storage_;
};

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DOCUMENT_HPP_INCLUDED */
