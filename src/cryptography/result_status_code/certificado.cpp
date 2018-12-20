#include "deep/cryptography/result_status_code/certificado.hpp"
#include "deep/core/show_message_and_exit.hpp"

deep::cryptography::result_status_code::certificado::~certificado()
{
}

deep::cryptography::result_status_code::certificado &deep::cryptography::result_status_code::certificado::instance() noexcept
{
    static deep::cryptography::result_status_code::certificado p;
    return p;
}

const char * deep::cryptography::result_status_code::certificado::get_name() const noexcept
{
    return "deepbase-cryptography-certificado";
}

const char * deep::cryptography::result_status_code::certificado::get_message(deep::core::result::severity, int value) const noexcept
{
    switch(value) {
    case deep::cryptography::result_status_code::certificado::invalid.get_value():
        return "O certificado está inválido";
    case deep::cryptography::result_status_code::certificado::invalid_password.get_value():
        return "A senha do certificado está inválida";
    }

    this->item_not_found();
}

deep::core::result::category::id_value deep::cryptography::result_status_code::certificado::get_id() const noexcept
{
    static char p;
    return reinterpret_cast<deep::core::result::category::id_value>(&p);
}

deep::core::result::status_item deep::cryptography::result_status_code::certificado::create_invalid() noexcept
{
    deep::core::result::status_item item(invalid);
    return item;
}

deep::core::result::status_item deep::cryptography::result_status_code::certificado::create_invalid_password() noexcept
{
    deep::core::result::status_item item(invalid_password);
    return item;
}
