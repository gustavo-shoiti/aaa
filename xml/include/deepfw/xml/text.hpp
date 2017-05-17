#ifndef __DEEPFW_XML_TEXT_HPP_INCLUDED
#define __DEEPFW_XML_TEXT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/node.hpp"

#include <string>

namespace deepfw {
namespace xml {

class DEEPFW_XMLLIBRARY_PUBLIC text : public deepfw::xml::node
{
public:
    explicit text(const std::string &c);
    text(const text &other);
    ~text();

    std::string contents() const;

    text &operator=(const text &other);

private:
    friend class deepfw::xml::node_ref;

    explicit text(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s);
    explicit text(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s);
};

/*** node_cast support ***/

namespace detail {

template <>
inline deepfw::xml::text *node_cast_impl(deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::text)
        return static_cast<deepfw::xml::text *>(n);

    return DEEPFW_NULLPTR;
}

template <>
inline const deepfw::xml::text *node_cast_impl(const deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::text)
        return static_cast<const deepfw::xml::text *>(n);

    return DEEPFW_NULLPTR;
}

} /* detail */

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_TEXT_HPP_INCLUDED */
