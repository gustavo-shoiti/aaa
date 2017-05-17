#ifndef __DEEPFW_XML_CDATA_SECTION_HPP_INCLUDED
#define __DEEPFW_XML_CDATA_SECTION_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/node.hpp"

#include <string>

namespace deepfw {
namespace xml {

class DEEPFW_XMLLIBRARY_PUBLIC cdata_section : public deepfw::xml::node
{
public:
    explicit cdata_section(const std::string &c);
    cdata_section(const cdata_section &other);
    ~cdata_section();

    std::string contents() const;

    cdata_section &operator=(const cdata_section &other);

private:
    friend class deepfw::xml::node_ref;

    explicit cdata_section(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s);
    explicit cdata_section(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s);
};

/*** node_cast support ***/

namespace detail {

template <>
inline deepfw::xml::cdata_section *node_cast_impl(deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::cdata_section)
        return static_cast<deepfw::xml::cdata_section *>(n);

    return DEEPFW_NULLPTR;
}

template <>
inline const deepfw::xml::cdata_section *node_cast_impl(const deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::cdata_section)
        return static_cast<const deepfw::xml::cdata_section *>(n);

    return DEEPFW_NULLPTR;
}

} /* detail */

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_CDATA_SECTION_HPP_INCLUDED */
