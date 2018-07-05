#include "deepfw/xml/result_status_code/process.hpp"

namespace {

class process_category_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severity, int value) const override;
};

}

const deepfw::core::result_category &deep::xml::result_status_code::get_result_enum_category(deep::xml::result_status_code::process) noexcept
{
    static process_category_impl cat;
    return cat;
}

/*** servico_evento_category_impl ***/
const char *process_category_impl::get_name() const noexcept
{
    return "deepbase-xmml-process";
}

std::string process_category_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deep::xml::result_status_code::process>(value)) {
    case deep::xml::result_status_code::process::erro_ao_ler_xml:
        return "Ocorreu um erro ao ler um xml";
    case deep::xml::result_status_code::process::erro_ao_escrever_xml:
        return "Ocorreu um erro ao escrever um xml";
    case deep::xml::result_status_code::process::erro_ao_canonicalizar:
        return "Não foi possível canonicalizar o xml";
    case deep::xml::result_status_code::process::erro_ao_executar_xpath:
        return "Ocorrer um erro ao processar o XPath";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}
