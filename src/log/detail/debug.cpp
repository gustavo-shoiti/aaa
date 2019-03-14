#include "deep/log/detail/debug.hpp"

#include <iostream>

namespace {

const char *level_to_char(deep::log::level level)
{
    switch (level) {
    case deep::log::level::critical: return "C";
    case deep::log::level::error: return "E";
    case deep::log::level::warning: return "W";
    case deep::log::level::information: return "I";
    case deep::log::level::debug: return "D";
    }

    return "?";
}

class debug_log : public deep::log::detail::backend_logger
{
public:
    debug_log(const deep::log::category &cat, const deep::log::level &level, deep::core::string_view message)
    {
        this->message_ = level_to_char(level);
        this->message_ += "|";
        this->message_ += cat.name();
        this->message_ += ", msg=\"";
        this->message_.append(message.data(), message.size());
        this->message_ += "\"";
    }

    void add_argument(deep::core::string_view name, deep::core::string_view value) override
    {
        this->message_ += ", ";
        this->message_.append(name.data(), name.size());
        this->message_ += "=\"";
        this->message_.append(value.data(), value.size());
        this->message_ += "\"";
    }

    void finish() override
    {
        std::cout << this->message_ << std::endl;
    }

private:
    std::string message_;
};

}

void deep::log::detail::debug::initialize(deep::core::result::stack &)
{
}

std::unique_ptr<deep::log::detail::backend_logger> deep::log::detail::debug::create_log(const deep::log::category &cat, const deep::log::level &level, deep::core::string_view message)
{
    return std::make_unique<debug_log>(cat, level, message);
}

void deep::log::detail::debug::finalize()
{
}
