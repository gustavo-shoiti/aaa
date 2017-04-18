#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_SERVICES_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_SERVICES_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/document_service.hpp"
#include "deepfw/xml/detail/backend/element_service.hpp"

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

/* [C++11]: final */
class DEEPFW_XMLLIBRARY_PRIVATE document_service : public deepfw::xml::detail::backend::document_service
{
public:
    document_service();
    ~document_service();

    void construct(deepfw::xml::detail::node_storage &storage); /* [C++11]: override */
    void destruct(deepfw::xml::detail::node_storage &storage); /* [C++11]: override */
    void copy_construct(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source); /* [C++11]: override */
    void copy_assign(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source); /* [C++11]: override */
//    void move_construct(deepfw::xml::detail::node_storage &target, deepfw::xml::detail::node_storage &source); /* [C++11]: override */

    std::string get_node_name(const deepfw::xml::detail::node_storage &) const; /* [C++11]: override */
    std::string get_node_value(const deepfw::xml::detail::node_storage &) const; /* [C++11]: override */

    bool load_from_file(deepfw::xml::detail::node_storage &target, const std::string &file); /* [C++11]: override */
    bool load_from_buffer(deepfw::xml::detail::node_storage &target, const char *buffer, std::size_t buffer_size); /* [C++11]: override */
};

/* [C++11]: final */
class DEEPFW_XMLLIBRARY_PRIVATE element_service : public deepfw::xml::detail::backend::element_service
{
public:
    element_service();
    ~element_service();

    void construct(deepfw::xml::detail::node_storage &storage, const std::string &name); /* [C++11]: override */
    void destruct(deepfw::xml::detail::node_storage &storage); /* [C++11]: override */
    void copy_construct(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source); /* [C++11]: override */
    void copy_assign(deepfw::xml::detail::node_storage &target, const deepfw::xml::detail::node_storage &source); /* [C++11]: override */
//    void move_construct(deepfw::xml::detail::node_storage &target, deepfw::xml::detail::node_storage &source); /* [C++11]: override */

    std::string get_node_name(const deepfw::xml::detail::node_storage &storage) const; /* [C++11]: override */
    std::string get_node_value(const deepfw::xml::detail::node_storage &) const; /* [C++11]: override */
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* backend */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_SERVICES_HPP_INCLUDED */
