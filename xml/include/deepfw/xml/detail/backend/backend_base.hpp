#ifndef __DEEPFW_XML_DETAIL_BACKEND_BACKEND_BASE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_BACKEND_BASE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/generic_storage.hpp"

#include <string>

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

    /* document support */
    virtual void construct(deepfw::xml::detail::backend::document_storage &storage) = 0;
    virtual bool construct(deepfw::xml::detail::backend::document_storage &storage, const std::string &file_name) = 0; /* [C++11]: noexcept */
    virtual bool construct(deepfw::xml::detail::backend::document_storage &storage, const char *buffer, std::size_t buffer_size) = 0; /* [C++11]: noexcept */
    virtual void destruct(deepfw::xml::detail::backend::document_storage &storage) = 0; /* [C++11]: noexcept */
    virtual void copy_construct(deepfw::xml::detail::backend::document_storage &target, const deepfw::xml::detail::backend::document_storage &source) = 0;
    virtual void copy_assign(deepfw::xml::detail::backend::document_storage &target, const deepfw::xml::detail::backend::document_storage &source) = 0;
    virtual void move_construct(deepfw::xml::detail::backend::document_storage &target, deepfw::xml::detail::backend::document_storage &source) = 0; /* [C++11]: noexcept */
    virtual bool get_root_element(deepfw::xml::detail::backend::element_storage &es, const deepfw::xml::detail::backend::document_storage &ds) = 0;

    /* element support */
    virtual void construct(deepfw::xml::detail::backend::element_storage &storage, const std::string &name) = 0;
    virtual void destruct(deepfw::xml::detail::backend::element_storage &storage) = 0; /* [C++11]: noexcept */
    virtual void copy_construct(deepfw::xml::detail::backend::element_storage &target, const deepfw::xml::detail::backend::element_storage &source) = 0;
    virtual void copy_assign(deepfw::xml::detail::backend::element_storage &target, const deepfw::xml::detail::backend::element_storage &source) = 0;
    virtual void move_construct(deepfw::xml::detail::backend::element_storage &target, deepfw::xml::detail::backend::element_storage &source) = 0; /* [C++11]: noexcept */
    virtual std::string get_name(const deepfw::xml::detail::backend::element_storage &storage) = 0;
};

DEEPFW_XMLLIBRARY_PRIVATE deepfw::xml::detail::backend::backend_base *get_backend(); /* FIXME: return an error_condition in case of failure */

} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_BACKEND_BASE_HPP_INCLUDED */
