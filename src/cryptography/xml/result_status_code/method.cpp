#include "deep/cryptography/xml/result_status_code/method.hpp"

#include "deep/core/show_message_and_exit.hpp"

namespace {

class method_category_impl final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deep::core::result_severity severity, int value) const override;
};

}

const deep::core::result_category &deep::core::result_category_for_enum<deep::cryptography::xml::result_status_code::method>::get(const deep::cryptography::xml::result_status_code::method &) noexcept
{
    static method_category_impl cat;
    return cat;
}

/*** method_category_impl ***/
const char *method_category_impl::get_name() const noexcept
{
    return "deepbase-cryptography-xml-method";
}

std::string method_category_impl::get_message(deep::core::result_severity, int value) const
{
    switch(static_cast<deep::cryptography::xml::result_status_code::method>(value)) {
    case deep::cryptography::xml::result_status_code::method::identificador_nao_encontrado:
        return "O identificador requisitado não foi encontrado";
    case deep::cryptography::xml::result_status_code::method::valor_invalido:
        return "O método requisitado não foi encontrado";
    }

    deep::core::show_message_and_exit("Valor não identificado para o enum 'deep::cryptography::xml::result_status_code::method'", 1);
}
