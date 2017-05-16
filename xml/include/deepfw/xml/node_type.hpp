#ifndef __DEEPFW_XML_NODE_TYPE_HPP_INCLUDED
#define __DEEPFW_XML_NODE_TYPE_HPP_INCLUDED

#include "deepfw/core/enum.hpp"

namespace deepfw {
namespace xml {

DEEPFW_SCOPEDENUM_BEGIN(node_type)
    document,
    element,
    text,
    cdata_section
DEEPFW_SCOPEDENUM_END(node_type)

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_NODE_TYPE_HPP_INCLUDED */
