#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_IMPL_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_IMPL_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/backend_base.hpp"
#include "deepfw/xml/detail/backend/libxml2/services.hpp"

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

/* [C++11]: final */
class DEEPFW_XMLLIBRARY_PRIVATE backend_impl : public deepfw::xml::detail::backend::backend_base
{
public:
    backend_impl();
    virtual ~backend_impl();

    deepfw::xml::detail::backend::document_service &get_document_service(); /* [C++11]: override */
    deepfw::xml::detail::backend::element_service &get_element_service(); /* [C++11]: override */

private:
    deepfw::xml::detail::backend::libxml2::document_service document_service_;
    deepfw::xml::detail::backend::libxml2::element_service element_service_;
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* backend */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_IMPL_HPP_INCLUDED */
