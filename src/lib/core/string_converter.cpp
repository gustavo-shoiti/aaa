#include "deep/core/string_converter.hpp"

deep::core::converter_result_category::~converter_result_category()
{
}

const char *deep::core::converter_result_category::get_name() const noexcept
{
    return "deepbase-core-converter_result_category";
}

const char *deep::core::converter_result_category::get_message(deep::core::result::severity, int value) const noexcept
{
    switch (value) {
    case deep::core::converter_result_code::invalid_converter_parameter_t::get_value():
        return "Parâmetro do converter com valor inválido";
    case deep::core::converter_result_code::unsupported_argument_t::get_value():
        return "Argumento de conversão inválidos";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::core::converter_result_category::create(deep::core::result::stack::item &, deep::core::converter_result_code::invalid_converter_parameter_t) const
{
}

void deep::core::converter_result_category::create(deep::core::result::stack::item &, deep::core::converter_result_code::unsupported_argument_t) const
{
}

const deep::core::converter_result_category &deep::core::converter_result_category::instance() noexcept
{
    static deep::core::converter_result_category cat;
    return cat;
}
