#ifndef __DEEP_XML_NODE_TYPE_HPP_INCLUDED
#define __DEEP_XML_NODE_TYPE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

enum class node_type {
    document,
    element,
    text,
    cdata_section
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_NODE_TYPE_HPP_INCLUDED */
