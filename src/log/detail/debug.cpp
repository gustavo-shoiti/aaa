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
    debug_log(const deep::log::category &cat, const deep::log::level &level, const char *message)
    {
        this->message_ = level_to_char(level);
        this->message_ += "|";
        this->message_ += cat.name();
        this->message_ += ", msg=\"";
        this->message_ += message;
        this->message_ += "\"";
    }

    void add_argument(const char *name, const char *value) override
    {
        this->message_ += ", ";
        this->message_ += name;
        this->message_ += "=\"";
        this->message_ += value;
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

std::unique_ptr<deep::log::detail::backend_logger> deep::log::detail::debug::create_log(const deep::log::category &cat, const deep::log::level &level, const char *message, std::size_t)
{
    return std::make_unique<debug_log>(cat, level, message);
}

void deep::log::detail::debug::finalize()
{
}
