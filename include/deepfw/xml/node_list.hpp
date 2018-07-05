#ifndef __DEEP_XML_NODE_LIST_HPP_INCLUDED
#define __DEEP_XML_NODE_LIST_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/node.hpp"

#include <list>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

using node_list = std::list<deep::xml::node *>;

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_NODE_LIST_HPP_INCLUDED */
