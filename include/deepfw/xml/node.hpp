#ifndef DEEP_XML_NODE_HPP_INCLUDED
#define DEEP_XML_NODE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/node_type.hpp"

#include "deepfw/core/pimpl.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class text;
class cdata_section;
class element;

class DEEP_XMLLIBRARY_PUBLIC node
{
public:
    explicit node(deep::xml::text &&t);
    explicit node(const deep::xml::text &t);
    explicit node(deep::xml::cdata_section &&cdata);
    explicit node(const deep::xml::cdata_section &cdata);
    explicit node(deep::xml::element &&e);
    explicit node(const deep::xml::element &e);
    node(node &&other); /* FIXME: noexcept */
    node(const node &other);
    ~node();

    deep::xml::node_type get_type() const noexcept;

    deep::xml::text *as_text() noexcept;
    const deep::xml::text *as_text() const noexcept;

    deep::xml::cdata_section *as_cdata_section() noexcept;
    const deep::xml::cdata_section *as_cdata_section() const noexcept;

    deep::xml::element *as_element() noexcept;
    const deep::xml::element *as_element() const noexcept;

    node &operator=(node &&other); /* FIXME: noexcept */
    node &operator=(const node &other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_NODE_HPP_INCLUDED */
