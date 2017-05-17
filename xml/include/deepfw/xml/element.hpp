#ifndef __DEEPFW_XML_ELEMENT_HPP_INCLUDED
#define __DEEPFW_XML_ELEMENT_HPP_INCLUDED

#include "deepfw/xml/node.hpp"
#include "deepfw/xml/detail/config.hpp"

#include <string>

namespace deepfw {
namespace xml {

class document;
class node_ref;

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
    friend class deepfw::xml::node_ref;

    explicit element(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s);
    explicit element(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s);
};

/*** node_cast support ***/

namespace detail {

template <>
inline deepfw::xml::element *node_cast_impl(deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::element)
        return static_cast<deepfw::xml::element *>(n);

    return DEEPFW_NULLPTR;
}

template <>
inline const deepfw::xml::element *node_cast_impl(const deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::element)
        return static_cast<const deepfw::xml::element *>(n);

    return DEEPFW_NULLPTR;
}

} /* detail */

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_ELEMENT_HPP_INCLUDED */
