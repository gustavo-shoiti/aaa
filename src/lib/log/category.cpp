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
