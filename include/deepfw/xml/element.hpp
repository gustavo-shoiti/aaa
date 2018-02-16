#ifndef __DEEPFW_XML_ELEMENT_HPP_INCLUDED
#define __DEEPFW_XML_ELEMENT_HPP_INCLUDED

#include "deepfw/xml/node.hpp"
#include "deepfw/xml/attribute.hpp"
#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/optional.hpp"

#include <string>
#include <vector>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY element final : public deepfw::xml::node
{
public:
    explicit element(const std::string &name);
    explicit element(const std::string &name, const std::string &text);
    element(const element &other);
    explicit element(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::node_storage &s);
    explicit element(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, const deepfw::xml::detail::node_storage &s);
    ~element();

    void set_attribute(const deepfw::xml::attribute &attr);
    void unset_attribute(const std::string &name);

    bool has_attribute(const std::string &name) const;
    std::vector<deepfw::xml::attribute> get_attributes() const;
    deepfw::core::optional<deepfw::xml::attribute> get_attribute(const std::string &name) const;

    element &operator=(const element &other);

private:
    void init(const std::string &name);
};

/*** node_cast support ***/

namespace detail {

template <>
inline deepfw::xml::element *node_cast_impl(deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::element)
        return static_cast<deepfw::xml::element *>(n);

    return nullptr;
}

template <>
inline const deepfw::xml::element *node_cast_impl(const deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::element)
        return static_cast<const deepfw::xml::element *>(n);

    return nullptr;
}

} /* detail */

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_ELEMENT_HPP_INCLUDED */
