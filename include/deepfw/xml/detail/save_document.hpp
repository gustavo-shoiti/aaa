#ifndef DEEP_XML_DETAIL_SAVEDOCUMENT_HPP_INCLUDED
#define DEEP_XML_DETAIL_SAVEDOCUMENT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/document.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {

DEEP_XMLLIBRARY_PRIVATE deepfw::core::byte_array save_document(const deep::xml::document &doc, deepfw::core::result_status &rs);

} /* detail */
DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DETAIL_SAVEDOCUMENT_HPP_INCLUDED */
