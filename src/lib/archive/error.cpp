#include "deep/archive/error.hpp"

deep::archive::result_category::~result_category()
{
}

const char *deep::archive::result_category::get_name() const noexcept
{
    return "deep-archive";
}

const char *deep::archive::result_category::get_message(int value) const noexcept
{
    switch(value) {
    case deep::archive::result_code::inactive_entry_t::get_value():
        return "The operation could not be completed because the specified entry is not active";

    case deep::archive::result_code::entry_already_active_t::get_value():
        return "An entry is already active";

    case deep::archive::result_code::invalid_entry_type_t::get_value():
        return "The specified entry type is invalid";

    case deep::archive::result_code::cannot_allocate_entry_t::get_value():
        return "An entry could not be allocated (probably due to not enough free memory)";

    case deep::archive::result_code::unsupported_format_t::get_value():
        return "The specified format is not supported";

    case deep::archive::result_code::unsupported_filter_t::get_value():
        return "The specified filter is not supported";

    case deep::archive::result_code::device_not_set_t::get_value():
        return "An 'io_device' need to be set in order to complete this operation";

    case deep::archive::result_code::out_of_memory_t::get_value():
        return "Out of memory";

    case deep::archive::result_code::generic_error_t::get_value():
        return "Generic error";

    case deep::archive::result_code::archive_not_open_t::get_value():
        return "The archive is closed";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::archive::result_category::create(deep::core::result::stack::item &, deep::archive::result_code::inactive_entry_t) const
{
}

void deep::archive::result_category::create(deep::core::result::stack::item &, deep::archive::result_code::entry_already_active_t) const
{
}

void deep::archive::result_category::create(deep::core::result::stack::item &, deep::archive::result_code::invalid_entry_type_t) const
{
}

void deep::archive::result_category::create(deep::core::result::stack::item &, deep::archive::result_code::cannot_allocate_entry_t) const
{
}

void deep::archive::result_category::create(deep::core::result::stack::item &i, deep::archive::result_code::unsupported_format_t, deep::archive::format fmt) const
{
    i.set_argument("format-code", std::to_string(static_cast<std::underlying_type_t<decltype(fmt)>>(fmt)));
}

void deep::archive::result_category::create(deep::core::result::stack::item &i, deep::archive::result_code::unsupported_filter_t, deep::archive::filter f) const
{
    i.set_argument("filter-code", std::to_string(static_cast<std::underlying_type_t<decltype(f)>>(f)));
}

void deep::archive::result_category::create(deep::core::result::stack::item &, deep::archive::result_code::device_not_set_t) const
{
}

void deep::archive::result_category::create(deep::core::result::stack::item &, deep::archive::result_code::out_of_memory_t) const
{
}

void deep::archive::result_category::create(deep::core::result::stack::item &i, deep::archive::result_code::generic_error_t, int return_value, int error_code, const std::string &message) const
{
    i.set_argument("return-value", std::to_string(return_value));
    i.set_argument("error-code", std::to_string(error_code));
    i.set_argument("message", message);
}

void deep::archive::result_category::create(deep::core::result::stack::item &, deep::archive::result_code::archive_not_open_t) const
{
}

const deep::archive::result_category &deep::archive::result_category::instance()
{
    static deep::archive::result_category cat;
    return cat;
}
