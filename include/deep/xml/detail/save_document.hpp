#ifndef DEEP_XML_DETAIL_SAVEDOCUMENT_HPP_INCLUDED
#define DEEP_XML_DETAIL_SAVEDOCUMENT_HPP_INCLUDED

#include "deep/xml/config.hpp"
#include "deep/xml/document.hpp"

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

DEEPBASE_XML_VISIBILITY_HIDDEN deep::core::byte_array save_document(const deep::xml::document &doc, deep::core::result::status &rs);

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DETAIL_SAVEDOCUMENT_HPP_INCLUDED */
