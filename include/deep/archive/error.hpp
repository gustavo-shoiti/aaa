#ifndef DEEP_ARCHIVE_ERROR_HPP_INCLUDED
#define DEEP_ARCHIVE_ERROR_HPP_INCLUDED

#include "deep/archive/config.hpp"
#include "deep/archive/format.hpp"
#include "deep/archive/filter.hpp"

#include "deep/core/result/status.hpp"

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_ARCHIVE_VISIBILITY_CLASS error_code : public deep::core::result::category
{
public:

    static constexpr deep::core::result::status_code<error_code, 1> inactive_entry{};
    static constexpr deep::core::result::status_code<error_code, 2> entry_already_active{};
    static constexpr deep::core::result::status_code<error_code, 3> entry_type_invalid{};
    static constexpr deep::core::result::status_code<error_code, 4> entry_allocating_error{};
    static constexpr deep::core::result::status_code<error_code, 5> unsupported_format{};
    static constexpr deep::core::result::status_code<error_code, 6> unsupported_filter{};
    static constexpr deep::core::result::status_code<error_code, 7> generic_error{};

    ~error_code();

    const char * get_name() const noexcept;
    const char * get_message(deep::core::result::severity severity, int value) const noexcept;
    id_value get_id() const noexcept;

    static deep::core::result::status_item create_inactive_entry() noexcept;
    static deep::core::result::status_item create_entry_already_active() noexcept;
    static deep::core::result::status_item create_entry_type_invalid() noexcept;
    static deep::core::result::status_item create_entry_allocating_error() noexcept;
    static deep::core::result::status_item create_unsupported_format(deep::archive::format fmt) noexcept;
    static deep::core::result::status_item create_unsupported_filter(deep::archive::filter f) noexcept;
    static deep::core::result::status_item create_generic_error(int return_value, int error_code, const std::string &message) noexcept;

private:
    friend deep::core::result::status_item;
    static error_code &instance() noexcept;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

#endif /* DEEP_ARCHIVE_ERROR_HPP_INCLUDED */
