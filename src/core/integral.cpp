#include "deep/core/integral.hpp"

const deep::core::result::code<deep::core::integral_conversion_error, 1> deep::core::integral_conversion_error::overflow{};
const deep::core::result::code<deep::core::integral_conversion_error, 2> deep::core::integral_conversion_error::invalid_value{};

deep::core::integral_conversion_error::~integral_conversion_error()
{
}

const char *deep::core::integral_conversion_error::get_name() const noexcept
{
    return "deep-core-integralconversionerror";
}

const char *deep::core::integral_conversion_error::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::core::integral_conversion_error::overflow.get_value():
        return "The string value is too big for the target type";

    case deep::core::integral_conversion_error::invalid_value.get_value():
        return "The string value is not a number";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::core::integral_conversion_error::create(deep::core::result::stack::item &item, decltype(deep::core::integral_conversion_error::overflow), const std::string &str) const
{
    item.set_argument("string_value", str);
}

void deep::core::integral_conversion_error::create(deep::core::result::stack::item &item, decltype(deep::core::integral_conversion_error::invalid_value), const std::string &str) const
{
    item.set_argument("string_value", str);
}

const deep::core::integral_conversion_error &deep::core::integral_conversion_error::instance() noexcept
{
    static integral_conversion_error cat;
    return cat;
}
