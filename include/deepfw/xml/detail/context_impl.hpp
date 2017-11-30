#ifndef __DEEPFW_XML_DETAIL_CONTEXT_IMPL_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_CONTEXT_IMPL_HPP_INCLUDED

#include "deepfw/xml/context.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {

template <typename Backend>
class DEEPFW_XMLLIBRARY_PRIVATE context_impl : public deepfw::xml::context
{
public:
    typedef typename Backend::node_handler_type node_handler_type;
    typedef typename Backend::document_handler_type document_handler_type;
    typedef typename Backend::element_handler_type element_handler_type;
    typedef typename Backend::iterator_handler_type iterator_handler_type;
    typedef typename Backend::text_handler_type text_handler_type;
    typedef typename Backend::cdata_section_handler_type cdata_section_handler_type;

    context_impl();
    ~context_impl();

    bool initialize_backend();
    void finalize_backend();
    bool thread_initialize_backend();
    void thread_finalize_backend();

    node_handler_type get_node_handler();
    document_handler_type get_document_handler();
    element_handler_type get_element_handler();
    iterator_handler_type get_iterator_handler();
    text_handler_type get_text_handler();
    cdata_section_handler_type get_cdata_section_handler();

private:
    Backend backend_;
};

} /* detail */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

template <typename Backend>
inline deepfw::xml::detail::context_impl<Backend>::context_impl()
{
}

template <typename Backend>
inline deepfw::xml::detail::context_impl<Backend>::~context_impl()
{
}

template <typename Backend>
inline bool deepfw::xml::detail::context_impl<Backend>::initialize_backend()
{
    return this->backend_.on_global_initialize();
}

template <typename Backend>
inline void deepfw::xml::detail::context_impl<Backend>::finalize_backend()
{
    return this->backend_.on_global_finalize();
}

template <typename Backend>
inline bool deepfw::xml::detail::context_impl<Backend>::thread_initialize_backend()
{
    return this->backend_.on_thread_initialize();
}

template <typename Backend>
inline void deepfw::xml::detail::context_impl<Backend>::thread_finalize_backend()
{
    return this->backend_.on_thread_finalize();
}

template <typename Backend>
inline typename deepfw::xml::detail::context_impl<Backend>::node_handler_type deepfw::xml::detail::context_impl<Backend>::get_node_handler()
{
    return this->backend_.get_node_handler();
}

template <typename Backend>
inline typename deepfw::xml::detail::context_impl<Backend>::document_handler_type deepfw::xml::detail::context_impl<Backend>::get_document_handler()
{
    return this->backend_.get_document_handler();
}

template <typename Backend>
inline typename deepfw::xml::detail::context_impl<Backend>::element_handler_type deepfw::xml::detail::context_impl<Backend>::get_element_handler()
{
    return this->backend_.get_element_handler();
}

template <typename Backend>
inline typename deepfw::xml::detail::context_impl<Backend>::iterator_handler_type deepfw::xml::detail::context_impl<Backend>::get_iterator_handler()
{
    return this->backend_.get_iterator_handler();
}

template <typename Backend>
inline typename deepfw::xml::detail::context_impl<Backend>::text_handler_type deepfw::xml::detail::context_impl<Backend>::get_text_handler()
{
    return this->backend_.get_text_handler();
}

template <typename Backend>
inline typename deepfw::xml::detail::context_impl<Backend>::cdata_section_handler_type deepfw::xml::detail::context_impl<Backend>::get_cdata_section_handler()
{
    return this->backend_.get_cdata_section_handler();
}

#endif /* __DEEPFW_XML_DETAIL_CONTEXT_IMPL_HPP_INCLUDED */
