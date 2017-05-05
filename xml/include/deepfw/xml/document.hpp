#ifndef __DEEPFW_XML_DOCUMENT_HPP_INCLUDED
#define __DEEPFW_XML_DOCUMENT_HPP_INCLUDED

#include "deepfw/xml/node.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/detail/config.hpp"

namespace deepfw {
namespace xml {
namespace detail {
    class node_ref;
}

class document;

DEEPFW_XMLLIBRARY_PUBLIC deepfw::xml::document load_document(const std::string &file_name);
DEEPFW_XMLLIBRARY_PUBLIC deepfw::xml::document load_document(const char *buffer, std::size_t buffer_size);
DEEPFW_XMLLIBRARY_PUBLIC bool save_document(const deepfw::xml::document &doc, const std::string &file_name);

class DEEPFW_XMLLIBRARY_PUBLIC document /* [C++11]: final */ : public deepfw::xml::node
{
public:
    document();
    document(const document &other);
    ~document();

    deepfw::xml::element *get_root_element();
    const deepfw::xml::element *get_root_element() const;

    document &operator=(const document &other);

private:
    friend class deepfw::xml::detail::node_ref;
    friend document deepfw::xml::load_document(const std::string &);
    friend document deepfw::xml::load_document(const char *, std::size_t);
    friend bool deepfw::xml::save_document(const document &, const std::string &);

    explicit document(deepfw::xml::detail::backend::backend_context &c, deepfw::xml::detail::backend::generic_storage &s);

    mutable deepfw::xml::element *root_element_;
};

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DOCUMENT_HPP_INCLUDED */
