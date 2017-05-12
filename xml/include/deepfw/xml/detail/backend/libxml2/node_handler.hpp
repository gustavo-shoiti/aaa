#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_NODE_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_NODE_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/node_type.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

struct DEEPFW_XMLLIBRARY_PRIVATE node_handler
{
    deepfw::xml::detail::backend::node_type get_node_type(deepfw::xml::detail::backend::libxml2::backend_data_helper<const deepfw::xml::detail::backend_storage &> storage); /* [C++11]: noexcept */
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

inline deepfw::xml::detail::backend::node_type deepfw::xml::detail::backend::libxml2::node_handler::get_node_type(deepfw::xml::detail::backend::libxml2::backend_data_helper<const deepfw::xml::detail::backend_storage &> storage)
{
    return storage->type_;
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_NODE_HANDLER_HPP_INCLUDED */
