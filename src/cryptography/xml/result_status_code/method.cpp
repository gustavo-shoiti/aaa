#include "deep/cryptography/xml/result_status_code/method.hpp"
#include "deep/core/show_message_and_exit.hpp"

deep::cryptography::xml::result_status_code::method::~method()
{
}

deep::cryptography::xml::result_status_code::method &deep::cryptography::xml::result_status_code::method::instance() noexcept
{
    static deep::cryptography::xml::result_status_code::method p;
    return p;
}

const char * deep::cryptography::xml::result_status_code::method::get_name() const noexcept
{
    return "deepbase-cryptography-xml-method";
}

const char * deep::cryptography::xml::result_status_code::method::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::cryptography::xml::result_status_code::method::identificador_nao_encontrado.get_value():
        return "O identificador requisitado não foi encontrado";
    case deep::cryptography::xml::result_status_code::method::valor_invalido.get_value():
        return "O método requisitado não foi encontrado";
    }

    this->item_not_found();
}

deep::core::result::category::id_value deep::cryptography::xml::result_status_code::method::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::result::category::id_value>(&p);
}

deep::core::result::status_item deep::cryptography::xml::result_status_code::method::create_identificador_nao_encontrado(const std::string &identifier) noexcept
{
    deep::core::result::status_item item(deep::cryptography::xml::result_status_code::method::identificador_nao_encontrado);
    item.set_argument("identifier", identifier);
    return item;
}

deep::core::result::status_item deep::cryptography::xml::result_status_code::method::create_valor_invalido(const std::string &method_type, const std::string &method_value) noexcept
{
    deep::core::result::status_item item(deep::cryptography::xml::result_status_code::method::valor_invalido);
    item.set_argument("method-type", method_type);
    item.set_argument("method-value", method_value);
    return item;
}

deep::core::result::status_item deep::cryptography::xml::result_status_code::method::create_documento_vazio(const std::string &method_name) noexcept
{
    deep::core::result::status_item item(deep::cryptography::xml::result_status_code::method::documento_vazio);
    item.set_argument("method-name", method_name);
    return item;
}
