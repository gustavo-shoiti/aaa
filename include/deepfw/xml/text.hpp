#ifndef __DEEPFW_XML_TEXT_HPP_INCLUDED
#define __DEEPFW_XML_TEXT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/node.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY text : public deepfw::xml::node
{
public:
    explicit text(const std::string &c);
    explicit text(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::node_storage &s);
    explicit text(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, const deepfw::xml::detail::node_storage &s);
    text(const text &other);
    ~text();

    std::string contents() const;

    text &operator=(const text &other);
};

/*** node_cast support ***/

namespace detail {

template <>
inline deepfw::xml::text *node_cast_impl(deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::text)
        return static_cast<deepfw::xml::text *>(n);

    return nullptr;
}

template <>
inline const deepfw::xml::text *node_cast_impl(const deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::text)
        return static_cast<const deepfw::xml::text *>(n);

    return nullptr;
}

} /* detail */

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_TEXT_HPP_INCLUDED */
