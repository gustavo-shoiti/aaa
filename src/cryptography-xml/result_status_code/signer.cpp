#include "deepfw/cryptography-xml/result_status_code/signer.hpp"

namespace {

class signer_category_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severity, int value) const override;
};

}

const deepfw::core::result_category &deep::cryptography::xml::result_status_code::get_result_enum_category(deep::cryptography::xml::result_status_code::signer) noexcept
{
    static signer_category_impl cat;
    return cat;
}

/*** signer_category_impl ***/
const char *signer_category_impl::get_name() const noexcept
{
    return "deepbase-cryptography-xml-signer";
}

std::string signer_category_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deep::cryptography::xml::result_status_code::signer>(value)) {
    case deep::cryptography::xml::result_status_code::signer::template_incorreto:
        return "O template de assinatura informado está incorreto";
    case deep::cryptography::xml::result_status_code::signer::documento_invalido:
        return "O documento informado na assinatura é inválido";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}
