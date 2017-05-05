#ifndef __DEEPFW_XML_DETAIL_BACKEND_BACKEND_CONTEXT_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_BACKEND_CONTEXT_HPP_INCLUDED

#if !defined(DEEPFW_BUILDING_XML)
    #error Este arquivo pode ser utilizado somente pela deepfw
#endif

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/context_impl.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend.hpp"

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {

class DEEPFW_XMLLIBRARY_PRIVATE backend_context /* [C++11]: final */ : public deepfw::xml::detail::context_impl<deepfw::xml::detail::backend::libxml2::backend>
{
};

DEEPFW_XMLLIBRARY_PRIVATE inline deepfw::xml::detail::backend::backend_context &get_context() /* [C++11]: noexcept */
{
    return static_cast<deepfw::xml::detail::backend::backend_context &>(deepfw::xml::context::instance());
}

} /* backend */
} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_BACKEND_CONTEXT_HPP_INCLUDED */
