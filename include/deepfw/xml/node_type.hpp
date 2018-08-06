#ifndef DEEP_XML_NODETYPE_HPP_INCLUDED
#define DEEP_XML_NODETYPE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

enum class node_type : int {
    text,
    cdata_section,
    element
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_NODETYPE_HPP_INCLUDED */
