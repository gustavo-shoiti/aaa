#ifndef __DEEPFW_XML_NODE_HPP_INCLUDED
#define __DEEPFW_XML_NODE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"

#include "deepfw/xml/node_type.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class document;
class element;
class text;
class cdata_section;

struct nullnode_t {};

class node
{
    DEEPFW_DECLARE_PIMPL(node)
public:
    node(nullnode_t);

    explicit node(const deep::xml::document &document);
    explicit node(const element &element);
    explicit node(const text &text);
    explicit node(const cdata_section &cdata_section);

    node(deep::xml::document &&document);
    node(element &&element);
    node(text &&text);
    node(cdata_section &&cdata_section);

    node(const node &other);
    node(node &&other) noexcept;
    ~node();

    node_type get_type() const;

    node& operator=(nullnode_t);
    node& operator=(const node &other);
    node& operator=(node &&other);
};

extern deep::xml::nullnode_t nullnode;

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEPFW_XML_NODE_HPP_INCLUDED */

