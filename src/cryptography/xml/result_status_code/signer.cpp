#include "deep/cryptography/xml/result_status_code/signer.hpp"

#include "deep/core/show_message_and_exit.hpp"

namespace {

class signer_category_impl final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deep::core::result_severity severity, int value) const override;
};

}

const deep::core::result_category &deep::core::result_category_for_enum<deep::cryptography::xml::result_status_code::signer>::get(const deep::cryptography::xml::result_status_code::signer &) noexcept
{
    static signer_category_impl cat;
    return cat;
}

/*** signer_category_impl ***/
const char *signer_category_impl::get_name() const noexcept
{
    return "deepbase-cryptography-xml-signer";
}

std::string signer_category_impl::get_message(deep::core::result_severity, int value) const
{
    switch(static_cast<deep::cryptography::xml::result_status_code::signer>(value)) {
    case deep::cryptography::xml::result_status_code::signer::template_incorreto:
        return "O template de assinatura informado está incorreto";
    case deep::cryptography::xml::result_status_code::signer::documento_invalido:
        return "O documento informado na assinatura é inválido";
    }

    deep::core::show_message_and_exit("Valor não identificado para o enum 'deep::cryptography::xml::result_status_code::signer'", 1);
}
