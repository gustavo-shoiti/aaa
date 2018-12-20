#ifndef DEEP_XML_DETAIL_LOADDOCUMENT_HPP_INCLUDED
#define DEEP_XML_DETAIL_LOADDOCUMENT_HPP_INCLUDED

#include "deep/xml/config.hpp"
#include "deep/xml/document.hpp"

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

DEEPBASE_XML_VISIBILITY_HIDDEN deep::xml::document load_document(const deep::core::byte_array &bytes, deep::core::result::status &rs);

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DETAIL_LOADDOCUMENT_HPP_INCLUDED */
