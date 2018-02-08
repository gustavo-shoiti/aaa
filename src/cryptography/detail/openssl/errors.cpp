#include "deepfw/cryptography/detail/openssl/errors.hpp"

namespace {

class certificado_category_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severity, int value) const override;
};

}

const deepfw::core::result_category &deepfw::cryptography::detail::openssl::get_result_enum_category(deepfw::cryptography::detail::openssl::errors) noexcept
{
    static certificado_category_impl cat;
    return cat;
}

/*** openssl_category_impl ***/
const char *certificado_category_impl::get_name() const noexcept
{
    return "deepbase-cryptography-openssl";
}

std::string certificado_category_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deepfw::cryptography::detail::openssl::errors>(value)) {
    case deepfw::cryptography::detail::openssl::errors::generic:
        return "Ocorreu um erro interno na openssl";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}
