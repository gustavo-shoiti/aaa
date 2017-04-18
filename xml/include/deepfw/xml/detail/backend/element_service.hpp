#ifndef __DEEPFW_XML_DETAIL_BACKEND_ELEMENT_SERVICE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_ELEMENT_SERVICE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/service_base.hpp"

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {

class DEEPFW_XMLLIBRARY_PRIVATE element_service : public deepfw::xml::detail::backend::service_base
{
public:
    element_service();
    ~element_service();

    virtual void construct(deepfw::xml::detail::node_storage &storage, const std::string &name) = 0;
};

} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_ELEMENT_SERVICE_HPP_INCLUDED */
