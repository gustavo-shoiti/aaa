#ifndef __DEEP_XML_ATTRIBUTE_LIST_HPP_INCLUDED
#define __DEEP_XML_ATTRIBUTE_LIST_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/attribute.hpp"

#include <list>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

using attribute_list = std::list<deep::xml::attribute>;

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_ATTRIBUTE_LIST_HPP_INCLUDED */
