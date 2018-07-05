#ifndef __DEEP_XML_DETAIL_SAVE_DOCUMENT_HPP_INCLUDED
#define __DEEP_XML_DETAIL_SAVE_DOCUMENT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/document.hpp"

#include "deepfw/core/result_status.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {

deepfw::core::byte_array save_xml(const deep::xml::document &document, deepfw::core::result_status &rs);

} /* detail */
DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_DETAIL_SAVE_DOCUMENT_HPP_INCLUDED */
