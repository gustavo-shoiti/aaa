#ifndef DEEP_JSON_DETAIL_SAVE_HPP_INCLUDED
#define DEEP_JSON_DETAIL_SAVE_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/json/document.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

deep::core::byte_array DEEPBASE_JSON_VISIBILITY_HIDDEN save_document(const deep::json::document &document, deep::core::result::stack &rs);

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_DETAIL_SAVE_HPP_INCLUDED */
