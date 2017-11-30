#ifndef __DEEPFW_XML_NODE_TYPE_HPP_INCLUDED
#define __DEEPFW_XML_NODE_TYPE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

enum class node_type {
    document,
    element,
    text,
    cdata_section
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_NODE_TYPE_HPP_INCLUDED */
