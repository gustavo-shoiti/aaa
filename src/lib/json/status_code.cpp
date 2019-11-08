#include "deep/json/status_code.hpp"

deep::json::result_category::~result_category()
{
}

const deep::json::result_category &deep::json::result_category::instance() noexcept
{
    static deep::json::result_category cat;
    return cat;
}

const char *deep::json::result_category::get_name() const noexcept
{
    return "deep-json-status_code";
}

const char *deep::json::result_category::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::json::result_code::valor_invalido_t::get_value():
        return "Valor inválido.";
    case deep::json::result_code::parser_error_t::get_value():
        return "Erro ao realizar o parser do Json.";
    case deep::json::result_code::json_invalido_t::get_value():
        return "Formato de Json inválido.";
    case deep::json::result_code::erro_interno_t::get_value():
        return "Ocorreu um erro interno.";
    case deep::json::result_code::required_value_type_t::get_value():
        return "Tipo de valor requisitado é inválido.";
    case deep::json::result_code::unsupported_number_value_t::get_value():
        return "Tipo do valor numérico não suportado.";
    case deep::json::result_code::unsupported_value_type_t::get_value():
        return "Tipo de valor não suportado.";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::json::result_category::create(deep::core::result::stack::item &i, deep::json::result_code::valor_invalido_t, const std::string &path) const
{
    if (!path.empty())
        i.set_argument("element", path);
}

void deep::json::result_category::create(deep::core::result::stack::item &i, deep::json::result_code::parser_error_t, const std::string &message, const std::string &offset) const
{
    i.set_argument("error_message", message);
    i.set_argument("error_offset", offset);
}

void deep::json::result_category::create(deep::core::result::stack::item &i, deep::json::result_code::json_invalido_t, const std::string &path) const
{
    if (!path.empty())
        i.set_argument("element", path);
}

void deep::json::result_category::create(deep::core::result::stack::item &i, deep::json::result_code::erro_interno_t, const std::string &path) const
{
    if (!path.empty())
        i.set_argument("element", path);
}

void deep::json::result_category::create(deep::core::result::stack::item &i, deep::json::result_code::required_value_type_t, const std::string &tipo_requisitado, const std::string &tipo_atual) const
{
    i.set_argument("tipo_requisitado", tipo_requisitado);
    i.set_argument("tipo_atual", tipo_atual);
}

void deep::json::result_category::create(deep::core::result::stack::item &i, deep::json::result_code::unsupported_number_value_t, const std::string &path) const
{
    if (!path.empty())
        i.set_argument("element", path);
}

void deep::json::result_category::create(deep::core::result::stack::item &i, deep::json::result_code::unsupported_value_type_t, const std::string &path) const
{
    if (!path.empty())
        i.set_argument("element", path);
}
