#include "deep/log/status_code.hpp"

#include "deep/core/show_message_and_exit.hpp"

/*** deep::log::status_code ***/
deep::log::result_category::~result_category()
{
}

const deep::log::result_category &deep::log::result_category::instance() noexcept
{
    static deep::log::result_category cat;
    return cat;
}

const char *deep::log::result_category::get_name() const noexcept
{
    return "deepbase-log";
}

const char *deep::log::result_category::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::log::result_code::initialization_error_t::get_value():
        return "Erro durante a inicialização.";
    }

    this->show_invalid_value_message_and_exit(value);
}


void deep::log::result_category::create(deep::core::result::stack::item &i, deep::log::result_code::initialization_error_t, const std::string &message) const
{
    i.set_argument("message", message);
}
