#include "deep/cryptography/result_status_code/certificado.hpp"

#include "deep/core/show_message_and_exit.hpp"

namespace {

class certificado_category_impl final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deep::core::result_severity severity, int value) const override;
};

}

const deep::core::result_category &deep::core::result_category_for_enum<deep::cryptography::result_status_code::certificado>::get(const deep::cryptography::result_status_code::certificado &) noexcept
{
    static certificado_category_impl cat;
    return cat;
}

/*** servico_evento_category_impl ***/
const char *certificado_category_impl::get_name() const noexcept
{
    return "deepbase-cryptography-certificado";
}

std::string certificado_category_impl::get_message(deep::core::result_severity, int value) const
{
    switch(static_cast<deep::cryptography::result_status_code::certificado>(value)) {
    case deep::cryptography::result_status_code::certificado::senha_invalida:
        return "A senha do certificado está inválida";
    case deep::cryptography::result_status_code::certificado::invalido:
        return "O certificado está inválido";
    }

    deep::core::show_message_and_exit("Valor não identificado para o enum 'certificado'", 1);
}
