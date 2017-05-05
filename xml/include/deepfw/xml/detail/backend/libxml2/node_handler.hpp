#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_NODE_HANDLER_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_NODE_HANDLER_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/node_type.hpp"
#include "deepfw/xml/detail/backend/generic_storage.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"
#include "deepfw/xml/detail/backend/libxml2/element_handler.hpp"

#include <string>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

struct DEEPFW_XMLLIBRARY_PRIVATE node_handler
{
    explicit node_handler(deepfw::xml::detail::backend::libxml2::backend &ctx); /* [C++11]: noexcept */

    std::string get_name(const deepfw::xml::detail::backend::generic_storage &storage);
    std::string get_value(const deepfw::xml::detail::backend::generic_storage &);
    deepfw::xml::detail::backend::node_type get_node_type(const deepfw::xml::detail::backend::generic_storage &storage);

    deepfw::xml::detail::backend::libxml2::backend &ctx_;
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

inline deepfw::xml::detail::backend::libxml2::node_handler::node_handler(deepfw::xml::detail::backend::libxml2::backend &ctx)
    : ctx_(ctx)
{
}

inline std::string deepfw::xml::detail::backend::libxml2::node_handler::get_name(const deepfw::xml::detail::backend::generic_storage &storage)
{
    switch(DEEPFW_SCOPEDENUM_GET(this->get_node_type(storage))) {
    case deepfw::xml::detail::backend::node_type::document:
        return "#document";

    case deepfw::xml::detail::backend::node_type::element:
        return this->ctx_.get_element_handler().get_name(storage);
    }

    /* FIXME: utilizar assert/__builtin_unreachable */
    return std::string();
}

inline std::string deepfw::xml::detail::backend::libxml2::node_handler::get_value(const deepfw::xml::detail::backend::generic_storage &)
{
    return std::string();
}

inline deepfw::xml::detail::backend::node_type deepfw::xml::detail::backend::libxml2::node_handler::get_node_type(const deepfw::xml::detail::backend::generic_storage &storage)
{
    return storage.as<deepfw::xml::detail::backend::libxml2::backend_data>().type_;
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_NODE_HANDLER_HPP_INCLUDED */
