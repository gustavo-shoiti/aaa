#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_IMPL_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_IMPL_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deep/launcher/libxml2/functions.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

struct node_handler;
class document_handler;
class element_handler;
class iterator_handler;
class text_handler;
class cdata_section_handler;

class DEEPBASE_XMLLIBRARY_HIDDEN backend_impl
{
public:
    typedef deepfw::xml::detail::backend::libxml2::node_handler node_handler_type;
    typedef deepfw::xml::detail::backend::libxml2::document_handler document_handler_type;
    typedef deepfw::xml::detail::backend::libxml2::element_handler element_handler_type;
    typedef deepfw::xml::detail::backend::libxml2::iterator_handler iterator_handler_type;
    typedef deepfw::xml::detail::backend::libxml2::text_handler text_handler_type;
    typedef deepfw::xml::detail::backend::libxml2::cdata_section_handler cdata_section_handler_type;

    backend_impl();
    ~backend_impl();

    const deep::launcher::libxml2::functions *get_functions() const noexcept;

    node_handler_type get_node_handler(); /* [C++11]: noexcept */
    document_handler_type get_document_handler(); /* [C++11]: noexcept */
    element_handler_type get_element_handler(); /* [C++11]: noexcept */
    iterator_handler_type get_iterator_handler(); /* [C++11]: noexcept */
    text_handler_type get_text_handler(); /* [C++11]: noexcept */
    cdata_section_handler_type get_cdata_section_handler(); /* [C++11]: noexcept */
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* backend */

/*
* A inclusão destes arquivos é feita aqui para evitar problemas com
* recursividade e para permitir a dependencia circular.
*/
#include "deepfw/xml/detail/backend/libxml2/node_handler.hpp"
#include "deepfw/xml/detail/backend/libxml2/document_handler.hpp"
#include "deepfw/xml/detail/backend/libxml2/element_handler.hpp"
#include "deepfw/xml/detail/backend/libxml2/iterator_handler.hpp"
#include "deepfw/xml/detail/backend/libxml2/text_handler.hpp"
#include "deepfw/xml/detail/backend/libxml2/cdata_section_handler.hpp"
/* */

inline deepfw::xml::detail::backend::libxml2::backend_impl::node_handler_type deepfw::xml::detail::backend::libxml2::backend_impl::get_node_handler()
{
    return deepfw::xml::detail::backend::libxml2::backend_impl::node_handler_type();
}

inline deepfw::xml::detail::backend::libxml2::backend_impl::document_handler_type deepfw::xml::detail::backend::libxml2::backend_impl::get_document_handler()
{
    return deepfw::xml::detail::backend::libxml2::backend_impl::document_handler_type(*this);
}

inline deepfw::xml::detail::backend::libxml2::backend_impl::element_handler_type deepfw::xml::detail::backend::libxml2::backend_impl::get_element_handler()
{
    return deepfw::xml::detail::backend::libxml2::backend_impl::element_handler_type(*this);
}

inline deepfw::xml::detail::backend::libxml2::backend_impl::iterator_handler_type deepfw::xml::detail::backend::libxml2::backend_impl::get_iterator_handler()
{
    return deepfw::xml::detail::backend::libxml2::backend_impl::iterator_handler_type(*this);
}

inline deepfw::xml::detail::backend::libxml2::backend_impl::text_handler_type deepfw::xml::detail::backend::libxml2::backend_impl::get_text_handler()
{
    return deepfw::xml::detail::backend::libxml2::backend_impl::text_handler_type(*this);
}

inline deepfw::xml::detail::backend::libxml2::backend_impl::cdata_section_handler_type deepfw::xml::detail::backend::libxml2::backend_impl::get_cdata_section_handler()
{
    return deepfw::xml::detail::backend::libxml2::backend_impl::cdata_section_handler_type(*this);
}

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_BACKEND_IMPL_HPP_INCLUDED */
