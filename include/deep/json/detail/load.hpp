#ifndef DEEP_JSON_DETAIL_LOAD_HPP_INCLUED
#define DEEP_JSON_DETAIL_LOAD_HPP_INCLUED

#include "deep/json/config.hpp"
#include "deep/json/document.hpp"

#include "deep/core/result/stack.hpp"

#include "deep/core/byte_array.hpp"

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

deep::json::document DEEPBASE_JSON_VISIBILITY_HIDDEN load_document(const deep::core::byte_array &data, deep::core::result::stack &rs);

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */


#endif /* DEEP_JSON_DETAIL_LOAD_HPP_INCLUED */
