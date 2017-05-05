#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/node_type.hpp"
#include "deepfw/xml/detail/backend/libxml2/shared_data.hpp"

#include <libxml/tree.h>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

struct DEEPFW_XMLLIBRARY_PRIVATE backend_data
{
    deepfw::xml::detail::backend::node_type type_;
    deepfw::xml::detail::backend::libxml2::shared_data *shared_;

    union {
        xmlNode *node_;
        xmlDoc *document_;
    };

    explicit backend_data(deepfw::xml::detail::backend::node_type t) : type_(t), shared_(DEEPFW_NULLPTR), node_(DEEPFW_NULLPTR) {}
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* backend */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_DATA_HPP_INCLUDED */
