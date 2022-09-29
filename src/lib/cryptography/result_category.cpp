#include "deep/cryptography/result_category.hpp"

deep::cryptography::certificate_result_category::~certificate_result_category() = default;

const char *deep::cryptography::certificate_result_category::get_name() const noexcept
{
    return "deepbase-cryptography-certificate";
}

const char *deep::cryptography::certificate_result_category::get_message(int value) const noexcept
{
    switch(value) {
    case deep::cryptography::certificate_result_code::invalid_t::get_value():
        return "The certificate is not valid";

    case deep::cryptography::certificate_result_code::invalid_password_t::get_value():
        return "The password is not valid";

    case deep::cryptography::certificate_result_code::invalid_datetime_t::get_value():
        return "The datetime is not valid";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::cryptography::certificate_result_category::create(deep::core::result::stack::item &, deep::cryptography::certificate_result_code::invalid_t) const
{
}

void deep::cryptography::certificate_result_category::create(deep::core::result::stack::item &, deep::cryptography::certificate_result_code::invalid_password_t) const
{
}

void deep::cryptography::certificate_result_category::create(deep::core::result::stack::item &i, deep::cryptography::certificate_result_code::invalid_datetime_t, const std::string &datetime) const
{
    i.set_argument("value", datetime);
}

const deep::cryptography::certificate_result_category &deep::cryptography::certificate_result_category::instance() noexcept
{
    static deep::cryptography::certificate_result_category cat;
    return cat;
}

/* =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=- */
const char *deep::cryptography::cipher_result_category::get_name() const noexcept
{
    return "deepbase-cryptography-cipher";
}

const char *deep::cryptography::cipher_result_category::get_message(int value) const noexcept
{
    switch(value) {
        case deep::cryptography::cipher_result_code::invalid_key_length_t::get_value():
            return "O tamanho da chave não é válido";

        case deep::cryptography::cipher_result_code::invalid_iv_length_t::get_value():
            return "O tamanho do vetor de inicialização não é válido";

        case deep::cryptography::cipher_result_code::invalid_object_allocation_t::get_value():
            return "Objeto deep::cryptography::cipher não alocado corretamente";
    }

    this->show_invalid_value_message_and_exit(value);
}

void deep::cryptography::cipher_result_category::create(deep::core::result::stack::item &, deep::cryptography::cipher_result_code::invalid_key_length_t) const
{
}

void deep::cryptography::cipher_result_category::create(deep::core::result::stack::item &, deep::cryptography::cipher_result_code::invalid_iv_length_t) const
{
}

void deep::cryptography::cipher_result_category::create(deep::core::result::stack::item &, deep::cryptography::cipher_result_code::invalid_object_allocation_t) const
{
}

const deep::cryptography::cipher_result_category &deep::cryptography::cipher_result_category::instance() noexcept
{
    static deep::cryptography::cipher_result_category cat;
    return cat;
}
