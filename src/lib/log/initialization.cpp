#include "deep/log/initialization.hpp"

#include "deep/log/status_code.hpp"
#include "deep/log/detail/configuration.hpp"
#include "deep/log/detail/backend.hpp"

bool deep::log::set_backend(deep::log::backend bke, bool active, deep::core::result::stack &rs)
{
    for (std::size_t i = 0; i < deep::log::detail::get_backend_array_range(); i++) {
        if (deep::log::detail::get_backend_array_pointer()[i].backend_ == bke) {
            if (deep::log::detail::get_backend_array_pointer()[i].active_ == active) {
                rs.assign(deep::log::result_code::set_backend_error_t(), std::to_string(static_cast<int>(bke)), active);
                return false;
            }

            deep::log::detail::get_backend_array_pointer()[i].active_ = active;
            return true;
        }
    }

    rs.assign(deep::log::result_code::backend_type_error_t(), std::to_string(static_cast<int>(bke)));
    return false;
}

bool deep::log::set_backend(const std::vector<deep::log::backend> &bke, bool active, deep::core::result::stack &rs)
{
    for (auto i : bke) {
        if (!deep::log::set_backend(i, active, rs))
            return false;
    }

    return true;
}

bool deep::log::set_backend(const std::set<deep::log::backend> &bke, bool active, deep::core::result::stack &rs)
{
    for (auto i : bke) {
        if (!deep::log::set_backend(i, active, rs))
            return false;
    }

    return true;
}

void deep::log::set_rules(const std::string &name, const deep::log::rules &r)
{
    deep::log::detail::configuration::get_instance().set(name, r);
}

deep::core::converter_status deep::core::chars_converter<deep::log::backend>::make_chars(char *buffer, std::size_t &buffer_size, deep::log::backend b)
{
    if (buffer_size < 8) {
        buffer_size = 8;
        return deep::core::converter_status::insufficient_buffer;
    }

    switch(b) {
    case deep::log::backend::console:
        buffer_size = 7;
        std::memcpy(buffer, "console", buffer_size);
        break;
    case deep::log::backend::journald:
        buffer_size = 8;
        std::memcpy(buffer, "journald", buffer_size);
        break;
    case deep::log::backend::syslog:
        buffer_size = 6;
        std::memcpy(buffer, "syslog", buffer_size);
        break;
    default:
        return deep::core::converter_status::unsupported_argument;
    }

    return deep::core::converter_status::success;
}

deep::core::converter_status deep::core::value_converter<deep::log::backend>::make_value(deep::log::backend &b, const char *str, std::size_t size)
{
    if (((size == 7) && !std::strncmp(str, "console", size)) || ((size == 1) && !std::strncmp(str, "0", size)))
        b = deep::log::backend::console;
    else if (((size == 8) && !std::strncmp(str, "journald", size)) || ((size == 1) && !std::strncmp(str, "1", size)))
        b = deep::log::backend::journald;
    else if (((size == 6) && !std::strncmp(str, "syslog", size)) || ((size == 1) && !std::strncmp(str, "2", size)))
        b = deep::log::backend::syslog;
    else
        return deep::core::converter_status::unsupported_argument;

    return deep::core::converter_status::success;
}
