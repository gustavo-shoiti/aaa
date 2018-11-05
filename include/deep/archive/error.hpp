#ifndef DEEP_ARCHIVE_ERROR_HPP_INCLUDED
#define DEEP_ARCHIVE_ERROR_HPP_INCLUDED

#include "deep/archive/config.hpp"

#include "deep/core/result_status.hpp"

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_ARCHIVE_VISIBILITY_ENUM error_code : int {
    inactive_entry,
    entry_already_active,
    entry_type_invalid,
    entry_allocating_error,
    unsupported_format,
    unsupported_filter,
    generic_error
};

DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct DEEPBASE_ARCHIVE_VISIBILITY_CLASS result_category_for_enum<deep::archive::error_code>{ static const deep::core::result_category &get(const deep::archive::error_code &) noexcept; };
template <> struct result_status_can_be_constructed<deep::archive::error_code>{ static constexpr bool value = true; };

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_ARCHIVE_ERROR_HPP_INCLUDED */
