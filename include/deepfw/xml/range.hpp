#ifndef __DEEP_XML_RANGE_HPP_INCLUDED
#define __DEEP_XML_RANGE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/element.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

deep::xml::attribute_list& attr_range(deep::xml::element &e);
const deep::xml::attribute_list& attr_range(const deep::xml::element &e);

deep::xml::namespace_list& namespace_range(deep::xml::element &e);
const deep::xml::namespace_list& namespace_range(const deep::xml::element &e);

deep::xml::node_list& node_range(deep::xml::element &e);
const deep::xml::node_list& node_range(const deep::xml::element &e);

deep::xml::node_list& node_range(deep::xml::document &e);
const deep::xml::node_list& node_range(const deep::xml::document &e);

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_RANGE_HPP_INCLUDED */
