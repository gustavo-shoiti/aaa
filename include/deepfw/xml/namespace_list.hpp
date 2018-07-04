#ifndef __DEEP_XML_NAMESPACE_LIST_HPP_INCLUDED
#define __DEEP_XML_NAMESPACE_LIST_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/namespace_id.hpp"

#include <list>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

using namespace_list = std::list<deep::xml::namespace_id>;

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_NAMESPACE_LIST_HPP_INCLUDED */
