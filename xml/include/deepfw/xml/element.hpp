#ifndef __DEEPFW_XML_ELEMENT_HPP_INCLUDED
#define __DEEPFW_XML_ELEMENT_HPP_INCLUDED

#include "deepfw/xml/node.hpp"
#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/generic_storage.hpp"

#include <string>

namespace deepfw {
namespace xml {
namespace detail {
    class node_ref;
}

class document;

class DEEPFW_XMLLIBRARY_PUBLIC element /* [C++11]: final */ : public deepfw::xml::node
{
public:
    explicit element(const std::string &name);
    element(const element &other);
    ~element();

    //void set_attribute(const std::string &name, const std::string &value);

    element &operator=(const element &other);

private:
    friend class deepfw::xml::document;
    friend class deepfw::xml::detail::node_ref;

    element(deepfw::xml::detail::backend::backend_context &c, deepfw::xml::detail::backend::generic_storage &s);
};

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_ELEMENT_HPP_INCLUDED */
