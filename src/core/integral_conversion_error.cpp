#include "deep/core/integral_conversion_error.hpp"

#include "deep/core/show_message_and_exit.hpp"

namespace {

class integral_conversion_error_category_impl final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deep::core::result_severity severity, int value) const override;
};

}

const deep::core::result_category &deep::core::result_category_for_enum<deep::core::integral_conversion_error>::get(const deep::core::integral_conversion_error &) noexcept
{
    static integral_conversion_error_category_impl cat;
    return cat;
}

/*** servico_evento_category_impl ***/
const char *integral_conversion_error_category_impl::get_name() const noexcept
{
    return "deepbase-cryptography-certificado";
}

std::string integral_conversion_error_category_impl::get_message(deep::core::result_severity, int value) const
{
    switch(static_cast<deep::core::integral_conversion_error>(value)) {
    case deep::core::integral_conversion_error::overflow:
        return "Ocorreu um overflow ao converter um número inteiro";
    case deep::core::integral_conversion_error::valor_invalido:
        return "Um valor inválido foi encontrado durante a conversão";
    }

    deep::core::show_message_and_exit("Valor não identificado para o enum 'integral_conversion_error'", 1);
}
