#include "deep/core/integral_conversion_error.hpp"
#include "deep/core/show_message_and_exit.hpp"

deep::core::integral_conversion_error::~integral_conversion_error()
{
}

deep::core::integral_conversion_error &deep::core::integral_conversion_error::instance() noexcept
{
    static deep::core::integral_conversion_error p;
    return p;
}

const char * deep::core::integral_conversion_error::get_name() const noexcept
{
    return "deepbase-cryptography-certificado";
}

const char * deep::core::integral_conversion_error::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::core::integral_conversion_error::overflow.get_value():
        return "Ocorreu um overflow ao converter um número inteiro";
    case deep::core::integral_conversion_error::valor_invalido.get_value():
        return "Um valor inválido foi encontrado durante a conversão";
    }

    this->item_not_found();
}

deep::core::integral_conversion_error::id_value deep::core::integral_conversion_error::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::integral_conversion_error::id_value>(&p);
}

deep::core::result::status_item deep::core::integral_conversion_error::create_overflow() noexcept
{
    deep::core::result::status_item item(deep::core::integral_conversion_error::overflow);
    return item;
}

deep::core::result::status_item deep::core::integral_conversion_error::create_valor_invalido(const std::string &value) noexcept
{
    deep::core::result::status_item item(deep::core::integral_conversion_error::valor_invalido);
    item.set_argument("value", value);
    return item;
}
