#ifndef __DEEPFW_XML_DETAIL_BACKEND_DOCUMENT_SERVICE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_DOCUMENT_SERVICE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/service_base.hpp"

#include <string>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {

class DEEPFW_XMLLIBRARY_PRIVATE document_service : public deepfw::xml::detail::backend::service_base
{
public:
    document_service();
    ~document_service();

    virtual void construct(deepfw::xml::detail::node_storage &storage) = 0;

    virtual bool load_from_file(deepfw::xml::detail::node_storage &target, const std::string &file) = 0;
    virtual bool load_from_buffer(deepfw::xml::detail::node_storage &target, const char *buffer, std::size_t buffer_size) = 0;
};

} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_DOCUMENT_SERVICE_HPP_INCLUDED */
