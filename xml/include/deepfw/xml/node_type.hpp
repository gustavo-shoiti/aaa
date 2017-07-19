#ifndef __DEEPFW_XML_NODE_TYPE_HPP_INCLUDED
#define __DEEPFW_XML_NODE_TYPE_HPP_INCLUDED

namespace deepfw {
namespace xml {

enum class node_type {
    document,
    element,
    text,
    cdata_section
};

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_NODE_TYPE_HPP_INCLUDED */
