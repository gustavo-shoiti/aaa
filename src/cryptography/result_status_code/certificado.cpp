#include "deepfw/cryptography/result_status_code/certificado.hpp"

namespace {

class certificado_category_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severity, int value) const override;
};

}

const deepfw::core::result_category &deepfw::cryptography::result_status_code::get_result_enum_category(deepfw::cryptography::result_status_code::certificado) noexcept
{
    static certificado_category_impl cat;
    return cat;
}

/*** servico_evento_category_impl ***/
const char *certificado_category_impl::get_name() const noexcept
{
    return "deepbase-cryptography-certificado";
}

std::string certificado_category_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deepfw::cryptography::result_status_code::certificado>(value)) {
    case deepfw::cryptography::result_status_code::certificado::senha_invalida:
        return "A senha do certificado está inválida";
    case deepfw::cryptography::result_status_code::certificado::invalido:
        return "O certificado está inválido";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}
