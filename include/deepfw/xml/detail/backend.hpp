#ifndef __DEEPFW_XML_DETAIL_BACKEND_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_HPP_INCLUDED

#if !defined(DEEP_BUILDING_XML_LIBRARY)
    #error Este arquivo pode ser utilizado somente pela deepfw
#endif

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/context_impl.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_impl.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {

class DEEPBASE_XMLLIBRARY_HIDDEN backend_context final : public deepfw::xml::detail::context_impl<deepfw::xml::detail::backend::libxml2::backend_impl>
{
};

DEEPBASE_XMLLIBRARY_HIDDEN inline deepfw::xml::detail::backend_context &get_context() /* [C++11]: noexcept */
{
    return static_cast<deepfw::xml::detail::backend_context &>(deepfw::xml::context::instance());
}

} /* detail */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_HPP_INCLUDED */
