#ifndef DEEP_XML_NODETYPE_HPP_INCLUDED
#define DEEP_XML_NODETYPE_HPP_INCLUDED

#include "deep/xml/config.hpp"

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_XML_VISIBILITY_ENUM node_type : int {
    text,
    cdata_section,
    element
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_NODETYPE_HPP_INCLUDED */
