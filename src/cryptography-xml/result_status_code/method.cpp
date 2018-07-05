#include "deepfw/cryptography-xml/result_status_code/method.hpp"

namespace {

class method_category_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severity, int value) const override;
};

}

const deepfw::core::result_category &deep::cryptography::xml::result_status_code::get_result_enum_category(deep::cryptography::xml::result_status_code::method) noexcept
{
    static method_category_impl cat;
    return cat;
}

/*** method_category_impl ***/
const char *method_category_impl::get_name() const noexcept
{
    return "deepbase-cryptography-xml-method";
}

std::string method_category_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deep::cryptography::xml::result_status_code::method>(value)) {
    case deep::cryptography::xml::result_status_code::method::identificador_nao_encontrado:
        return "O identificador requisitado não foi encontrado";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}
