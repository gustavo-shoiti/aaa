#ifndef __DEEPFW_XML_DETAIL_BACKEND_NODE_TYPE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_NODE_TYPE_HPP_INCLUDED

#include "deepfw/core/enum.hpp"

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {

DEEPFW_SCOPEDENUM_BEGIN(node_type)
    document,
    element
DEEPFW_SCOPEDENUM_END(node_type)

} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_NODE_TYPE_HPP_INCLUDED */
