#ifndef __DEEPFW_XML_DETAIL_BACKEND_BACKEND_BASE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_BACKEND_BASE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/document_service.hpp"
#include "deepfw/xml/detail/backend/element_service.hpp"

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {

class DEEPFW_XMLLIBRARY_PRIVATE backend_base
{
    /* [C++11]: use = deleted */
    backend_base(const backend_base &);
    backend_base &operator=(const backend_base &);

public:
    backend_base();
    virtual ~backend_base();

    virtual deepfw::xml::detail::backend::document_service &get_document_service() = 0;
    virtual deepfw::xml::detail::backend::element_service &get_element_service() = 0;
};

DEEPFW_XMLLIBRARY_PRIVATE deepfw::xml::detail::backend::backend_base *get_backend(); /* FIXME: return an error_condition in case of failure */

} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_BACKEND_BASE_HPP_INCLUDED */
