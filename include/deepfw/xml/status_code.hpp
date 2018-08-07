#ifndef DEEP_XML_STATUSCODE_HPP_INCLUDED
#define DEEP_XML_STATUSCODE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/result_status.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

enum class status_code : int {
    namespace_not_found,
    namespace_already_exists,
    namespace_mismatch,
    namespace_in_use,
    attribute_not_found,
    attribute_already_exists,
    root_element_already_exists
};

enum class load_status_code : int {
    read_error,
    unknown_node_type,
    unexpected_node_type
};

enum class c14n_status_code : int {
    read_error,
    root_not_found,
    unknown_error
};

DEEP_XMLLIBRARY_PUBLIC const deepfw::core::result_category &get_result_enum_category(deep::xml::status_code code) noexcept;
DEEP_XMLLIBRARY_PUBLIC const deepfw::core::result_category &get_result_enum_category(deep::xml::load_status_code code) noexcept;
DEEP_XMLLIBRARY_PUBLIC const deepfw::core::result_category &get_result_enum_category(deep::xml::c14n_status_code code) noexcept;

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_STATUSCODE_HPP_INCLUDED */
