#ifndef DEEP_XML_STATUSCODE_HPP_INCLUDED
#define DEEP_XML_STATUSCODE_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include "deep/core/result_status.hpp"

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_XML_VISIBILITY_ENUM status_code : int {
    namespace_not_found,
    namespace_already_exists,
    namespace_mismatch,
    namespace_in_use,
    attribute_not_found,
    attribute_already_exists,
    root_element_already_exists,
    root_element_not_exists
};

enum class DEEPBASE_XML_VISIBILITY_ENUM load_status_code : int {
    read_error,
    unknown_node_type,
    unexpected_node_type
};

enum class DEEPBASE_XML_VISIBILITY_ENUM c14n_status_code : int {
    read_error,
    root_not_found,
    unknown_error
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */

namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct DEEPBASE_XML_VISIBILITY_CLASS result_category_for_enum<deep::xml::status_code> { static const deep::core::result_category &get(const deep::xml::status_code &) noexcept; };
template <> struct result_status_can_be_constructed<deep::xml::status_code> { static constexpr bool value = true; };

template <> struct DEEPBASE_XML_VISIBILITY_CLASS result_category_for_enum<deep::xml::load_status_code> { static const deep::core::result_category &get(const deep::xml::load_status_code &) noexcept; };
template <> struct result_status_can_be_constructed<deep::xml::load_status_code> { static constexpr bool value = true; };

template <> struct DEEPBASE_XML_VISIBILITY_CLASS result_category_for_enum<deep::xml::c14n_status_code> { static const deep::core::result_category &get(const deep::xml::c14n_status_code &) noexcept; };
template <> struct result_status_can_be_constructed<deep::xml::c14n_status_code> { static constexpr bool value = true; };

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_XML_STATUSCODE_HPP_INCLUDED */
