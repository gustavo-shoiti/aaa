#include "deep/log/category.hpp"

#include "deep/log/detail/configuration.hpp"

deep::log::rules::rules() noexcept : level_{deep::log::level::information} {}
deep::log::rules::rules(const deep::log::rules &) noexcept = default;
deep::log::rules::rules(deep::log::rules &&) noexcept = default;
deep::log::rules::~rules() noexcept = default;

deep::log::rules &deep::log::rules::operator=(const deep::log::rules &) noexcept = default;
deep::log::rules &deep::log::rules::operator=(deep::log::rules &&) noexcept = default;

void deep::log::rules::set_level(deep::log::level level)
{
    this->level_ = level;
}

deep::log::level deep::log::rules::get_level() const
{
    return this->level_;
}

bool deep::log::rules::level_enabled(deep::log::level level) const
{
    return (this->level_ >= level);
}

deep::log::category::category() = default;
deep::log::category::category(const std::string &str) : name_(str) { }
deep::log::category::category(const deep::log::category &) = default;
deep::log::category::category(deep::log::category &&) noexcept = default;
deep::log::category::~category() noexcept = default;

deep::log::category &deep::log::category::operator=(const deep::log::category &) = default;
deep::log::category &deep::log::category::operator=(deep::log::category &&) = default;

const char *deep::log::category::name() const
{
    return this->name_.data();
}

bool deep::log::category::is_critical_enabled() const
{
    deep::log::rules r = deep::log::detail::configuration::get_instance().get_rule(this->name_);

    return r.level_enabled(deep::log::level::critical);
}

bool deep::log::category::is_error_enabled() const
{
    deep::log::rules r = deep::log::detail::configuration::get_instance().get_rule(this->name_);

    return r.level_enabled(deep::log::level::error);
}

bool deep::log::category::is_warning_enabled() const
{
    deep::log::rules r = deep::log::detail::configuration::get_instance().get_rule(this->name_);

    return  r.level_enabled(deep::log::level::warning);
}

bool deep::log::category::is_information_enabled() const
{
    deep::log::rules r = deep::log::detail::configuration::get_instance().get_rule(this->name_);

    return r.level_enabled(deep::log::level::information);
}

bool deep::log::category::is_debug_enabled() const
{
    deep::log::rules r = deep::log::detail::configuration::get_instance().get_rule(this->name_);

    return  r.level_enabled(deep::log::level::debug);
}

deep::core::converter_status deep::core::chars_converter<deep::log::level>::make_chars(char *buffer, std::size_t &buffer_size, deep::log::level l)
{
    if (buffer_size < 11) {
        buffer_size = 11;
        return deep::core::converter_status::insufficient_buffer;
    }

    switch (l) {
    case deep::log::level::critical:
        buffer_size = 8;
        std::memcpy(buffer, "critical", buffer_size);
        break;
    case deep::log::level::error:
        buffer_size = 5;
        std::memcpy(buffer, "error", buffer_size);
        break;
    case deep::log::level::warning:
        buffer_size = 7;
        std::memcpy(buffer, "warning", buffer_size);
        break;
    case deep::log::level::information:
        buffer_size = 11;
        std::memcpy(buffer, "information", buffer_size);
        break;
    case deep::log::level::debug:
        buffer_size = 5;
        std::memcpy(buffer, "debug", buffer_size);
        break;
    default:
        return deep::core::converter_status::unsupported_argument;
    }

    return deep::core::converter_status::success;
}

deep::core::converter_status deep::core::value_converter<deep::log::level>::make_value(deep::log::level &l, const char *str, std::size_t size)
{
    if ((size == 8) && !std::strncmp(str, "critical", size))
        l = deep::log::level::critical;
    else if ((size == 5) && !std::strncmp(str, "error", size))
        l = deep::log::level::error;
    else if ((size == 7) && !std::strncmp(str, "warning", size))
        l = deep::log::level::warning;
    else if ((size == 11) && !std::strncmp(str, "information", size))
        l = deep::log::level::information;
    else if ((size == 5) && !std::strncmp(str, "debug", size))
        l = deep::log::level::debug;
    else
        return deep::core::converter_status::unsupported_argument;

    return deep::core::converter_status::success;
}
