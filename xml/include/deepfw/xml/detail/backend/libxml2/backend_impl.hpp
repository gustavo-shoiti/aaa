#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_IMPL_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_IMPL_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/backend_base.hpp"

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

    void construct(deepfw::xml::detail::backend::document_storage &storage); /* [C++11]: override */
    bool construct(deepfw::xml::detail::backend::document_storage &storage, const std::string &file_name); /* [C++11]: override */
    bool construct(deepfw::xml::detail::backend::document_storage &storage, const char *buffer, std::size_t buffer_size); /* [C++11]: override */
    void destruct(deepfw::xml::detail::backend::document_storage &storage); /* [C++11]: override */
    void copy_construct(deepfw::xml::detail::backend::document_storage &target, const deepfw::xml::detail::backend::document_storage &source); /* [C++11]: override */
    void copy_assign(deepfw::xml::detail::backend::document_storage &target, const deepfw::xml::detail::backend::document_storage &source); /* [C++11]: override */
    void move_construct(deepfw::xml::detail::backend::document_storage &target, deepfw::xml::detail::backend::document_storage &source); /* [C++11]: override */
    bool get_root_element(deepfw::xml::detail::backend::element_storage &es, const deepfw::xml::detail::backend::document_storage &ds); /* [C++11]: override */

    void construct(deepfw::xml::detail::backend::element_storage &storage, const std::string &name); /* [C++11]: override */
    void destruct(deepfw::xml::detail::backend::element_storage &storage); /* [C++11]: override */
    void copy_construct(deepfw::xml::detail::backend::element_storage &target, const deepfw::xml::detail::backend::element_storage &source); /* [C++11]: override */
    void copy_assign(deepfw::xml::detail::backend::element_storage &target, const deepfw::xml::detail::backend::element_storage &source); /* [C++11]: override */
    void move_construct(deepfw::xml::detail::backend::element_storage &target, deepfw::xml::detail::backend::element_storage &source); /* [C++11]: override */
    std::string get_name(const deepfw::xml::detail::backend::element_storage &storage); /* [C++11]: override */
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* backend */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_IMPL_HPP_INCLUDED */
