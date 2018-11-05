#include "deep/cryptography/detail/openssl/errors.hpp"

#include "deep/core/show_message_and_exit.hpp"

namespace {

class certificado_category_impl final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deep::core::result_severity severity, int value) const override;
};

}

const deep::core::result_category &deep::core::result_category_for_enum<deep::cryptography::detail::openssl::errors>::get(const deep::cryptography::detail::openssl::errors &) noexcept
{
    static certificado_category_impl cat;
    return cat;
}

/*** openssl_category_impl ***/
const char *certificado_category_impl::get_name() const noexcept
{
    return "deepbase-cryptography-openssl";
}

std::string certificado_category_impl::get_message(deep::core::result_severity, int value) const
{
    switch(static_cast<deep::cryptography::detail::openssl::errors>(value)) {
    case deep::cryptography::detail::openssl::errors::generic:
        return "Ocorreu um erro interno na openssl";
    }

    deep::core::show_message_and_exit("Valor não identificado para o enum 'openssl::errors'", 1);
}
