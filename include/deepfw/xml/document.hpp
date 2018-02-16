#ifndef __DEEPFW_XML_DOCUMENT_HPP_INCLUDED
#define __DEEPFW_XML_DOCUMENT_HPP_INCLUDED

#include "deepfw/xml/node.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/node_ref.hpp"
#include "deepfw/core/byte_array.hpp"
#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/optional.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class document;

DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool save_document(const deepfw::xml::document &doc, const std::string &file_name);
DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool save_document(const deepfw::xml::document &doc, deepfw::core::byte_array &buffer);

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY document final : public deepfw::xml::node
{
public:
    document();
    explicit document(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::node_storage &s);
    explicit document(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, const deepfw::xml::detail::node_storage &s);
    document(const document &other);
    ~document();

    deepfw::core::optional<deepfw::xml::node_ref<deepfw::xml::element>> get_root_element();
    deepfw::core::optional<deepfw::xml::node_ref<const deepfw::xml::element>> get_root_element() const;

    document &operator=(const document &other);

private:
    friend bool deepfw::xml::save_document(const deepfw::xml::document &, const std::string &);
    friend bool deepfw::xml::save_document(const deepfw::xml::document &, deepfw::core::byte_array &);
};

DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY deepfw::xml::document load_document(const std::string &file_name);
DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY deepfw::xml::document load_document(const char *buffer, std::size_t buffer_size);

/*** node_cast support ***/

namespace detail {

template <>
inline deepfw::xml::document *node_cast_impl(deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::document)
        return static_cast<deepfw::xml::document *>(n);

    return nullptr;
}

template <>
inline const deepfw::xml::document *node_cast_impl(const deepfw::xml::node *n)
{
    if(n->type() == deepfw::xml::node_type::document)
        return static_cast<const deepfw::xml::document *>(n);

    return nullptr;
}

} /* detail */

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_DOCUMENT_HPP_INCLUDED */
