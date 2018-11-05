#include "deep/archive/error.hpp"

namespace {

class archive_error_category_impl final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deep::core::result_severity severity, int value) const override;
};

}

const char *archive_error_category_impl::get_name() const noexcept
{
    return "sgdfe-archive";
}

std::string archive_error_category_impl::get_message(deep::core::result_severity, int value) const
{
    switch(static_cast<deep::archive::error_code>(value)) {
    case deep::archive::error_code::inactive_entry:
        return "The operation could not be completed because the specified entry is not active";

    case deep::archive::error_code::entry_already_active:
        return "An entry is already active";

    case deep::archive::error_code::entry_type_invalid:
        return "The specified type is invalid";

    case deep::archive::error_code::entry_allocating_error:
        return "";

    case deep::archive::error_code::unsupported_format:
        return "The specified format is not supported";

    case deep::archive::error_code::unsupported_filter:
        return "The specified filter is not supported";

    case deep::archive::error_code::generic_error:
        return "Generic error";
    }

    return "Unknown error code: " + std::to_string(value);
}

const deep::core::result_category &deep::core::result_category_for_enum<deep::archive::error_code>::get(const deep::archive::error_code &) noexcept
{
    static archive_error_category_impl cat;
    return cat;
}
