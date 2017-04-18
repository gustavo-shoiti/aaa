#ifndef __DEEPFW_XML_DETAIL_BACKEND_SERVICE_BASE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_SERVICE_BASE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/node_storage.hpp"

#include <string>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {

class DEEPFW_XMLLIBRARY_PRIVATE service_base
{
public:
    service_base();
    virtual ~service_base();

    virtual void destruct(deepfw::xml::detail::node_storage &storage) = 0;
    virtual void copy_construct(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source) = 0;
    virtual void copy_assign(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source) = 0;
//    virtual void move_construct(deepfw::xml::detail::node_storage &target, deepfw::xml::detail::node_storage &source) = 0;

    virtual std::string get_node_name(const deepfw::xml::detail::node_storage &storage) const = 0;
    virtual std::string get_node_value(const deepfw::xml::detail::node_storage &storage) const = 0;
};

} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_SERVICE_BASE_HPP_INCLUDED */
