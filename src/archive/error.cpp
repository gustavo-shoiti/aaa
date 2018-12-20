#include "deep/archive/error.hpp"

deep::archive::error_code::~error_code()
{
}

deep::archive::error_code &deep::archive::error_code::instance() noexcept
{
    static deep::archive::error_code p;
    return p;
}

const char * deep::archive::error_code::get_name() const noexcept
{
    return "sgdfe-archive";
}

const char * deep::archive::error_code::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::archive::error_code::inactive_entry.get_value():
        return "The operation could not be completed because the specified entry is not active";

    case deep::archive::error_code::entry_already_active.get_value():
        return "An entry is already active";

    case deep::archive::error_code::entry_type_invalid.get_value():
        return "The specified type is invalid";

    case deep::archive::error_code::entry_allocating_error.get_value():
        return "";

    case deep::archive::error_code::unsupported_format.get_value():
        return "The specified format is not supported";

    case deep::archive::error_code::unsupported_filter.get_value():
        return "The specified filter is not supported";

    case deep::archive::error_code::generic_error.get_value():
        return "Generic error";
    }

    this->item_not_found();
}

deep::core::result::category::id_value deep::archive::error_code::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::result::category::id_value>(&p);
}

deep::core::result::status_item deep::archive::error_code::create_inactive_entry() noexcept
{
    return deep::core::result::status_item(deep::archive::error_code::inactive_entry);
}

deep::core::result::status_item deep::archive::error_code::create_entry_already_active() noexcept
{
    return deep::core::result::status_item(deep::archive::error_code::entry_already_active);
}

deep::core::result::status_item deep::archive::error_code::create_entry_type_invalid() noexcept
{
    return deep::core::result::status_item(deep::archive::error_code::entry_type_invalid);
}

deep::core::result::status_item deep::archive::error_code::create_entry_allocating_error() noexcept
{
    return deep::core::result::status_item(deep::archive::error_code::entry_allocating_error);
}

deep::core::result::status_item deep::archive::error_code::create_unsupported_format(deep::archive::format fmt) noexcept
{
    deep::core::result::status_item item(deep::archive::error_code::unsupported_format);
    item.set_argument("format-code", std::to_string(static_cast<int>(fmt)));
    return item;
}

deep::core::result::status_item deep::archive::error_code::create_unsupported_filter(deep::archive::filter f) noexcept
{
    deep::core::result::status_item item(deep::archive::error_code::unsupported_filter);
    item.set_argument("filter-code", std::to_string(static_cast<int>(f)));
    return item;
}

deep::core::result::status_item deep::archive::error_code::create_generic_error(int return_value, int error_code, const std::string &message) noexcept
{
    deep::core::result::status_item item(deep::archive::error_code::generic_error);
    item.set_argument("return-value", std::to_string(return_value));
    item.set_argument("error-code", std::to_string(error_code));
    item.set_argument("message", message);
    return item;
}

