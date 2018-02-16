#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_NODE_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_NODE_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/node_type.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

struct DEEPBASE_XMLLIBRARY_HIDDEN node_handler
{
    deepfw::xml::node_type get_node_type(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage); /* [C++11]: noexcept */
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

inline deepfw::xml::node_type deepfw::xml::detail::backend::libxml2::node_handler::get_node_type(deepfw::xml::detail::backend::libxml2::const_backend_data_helper storage)
{
    return storage->type_;
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_NODE_HANDLER_HPP_INCLUDED */
