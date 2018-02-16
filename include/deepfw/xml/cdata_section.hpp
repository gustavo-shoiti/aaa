#ifndef __DEEPFW_XML_CDATA_SECTION_HPP_INCLUDED
#define __DEEPFW_XML_CDATA_SECTION_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/node.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY cdata_section : public deepfw::xml::node
{
public:
    explicit cdata_section(const std::string &c);
    explicit cdata_section(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::node_storage &s);
    explicit cdata_section(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, const deepfw::xml::detail::node_storage &s);
    cdata_section(const cdata_section &other);
    ~cdata_section();

    std::string contents() const;

    cdata_section &operator=(const cdata_section &other);
};

/*** node_cast support ***/

namespace detail {

template <>
inline deepfw::xml::cdata_section *node_cast_impl(deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::cdata_section)
        return static_cast<deepfw::xml::cdata_section *>(n);

    return nullptr;
}

template <>
inline const deepfw::xml::cdata_section *node_cast_impl(const deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::cdata_section)
        return static_cast<const deepfw::xml::cdata_section *>(n);

    return nullptr;
}

} /* detail */

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_CDATA_SECTION_HPP_INCLUDED */
