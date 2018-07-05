#ifndef __DEEP_XML_DETAIL_LOAD_DOCUMENT_HPP_INCLUDED
#define __DEEP_XML_DETAIL_LOAD_DOCUMENT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/xml/document.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

namespace detail {

deep::xml::document load_document(const deepfw::core::byte_array &bytes, deepfw::core::result_status &rs);

} /* detail */
DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_DETAIL_LOAD_DOCUMENT_HPP_INCLUDED */
