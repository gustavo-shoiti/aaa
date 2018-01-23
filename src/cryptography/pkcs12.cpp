#include "deepfw/cryptography/pkcs12.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deepfw/cryptography/detail/openssl/x509.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"

#include "deepfw/core/adjust_integral.hpp"

namespace  {

struct pkcs12_data {
    deepfw::cryptography::x509_certificate certificate_;
    deepfw::cryptography::evp_private_key private_key_;
    std::vector<deepfw::cryptography::x509_certificate> ca_;
};

}

DEEPFW_DEFINE_PIMPL(deepfw::cryptography::pkcs12, pkcs12_data)

deepfw::core::optional<deepfw::cryptography::pkcs12> deepfw::cryptography::load_pkcs12(const deepfw::core::byte_array &bytes_pkcs12, const std::string &password, deepfw::core::result_status &status)
{
    BIO * bio = deepfw::cryptography::detail::openssl::get_functions()->BIO_new_mem_buf(bytes_pkcs12.data(), deepfw::core::adjust_integral<int>(bytes_pkcs12.size()));

    if(nullptr == bio) {
        status.set_argument("bio", "erro ao alocar bio");
    }

    PKCS12 * p12 = deepfw::cryptography::detail::openssl::get_functions()->d2i_PKCS12_bio(bio, nullptr);
    deepfw::cryptography::detail::openssl::get_functions()->BIO_free(bio);

    X509 * x509 = nullptr;
    EVP_PKEY * pkey = nullptr;
    STACK_OF(X509) * ca = nullptr;

    if(!deepfw::cryptography::detail::openssl::get_functions()->PKCS12_parse(p12, password.data(), &pkey, &x509, &ca)) {
        status.set_severity(deepfw::core::result_severity::error);
        status.set_argument("parse", "erro ao efetuar parse do pkcs12, openssl: " + std::string(deepfw::cryptography::detail::openssl::get_functions()->ERR_error_string(deepfw::cryptography::detail::openssl::get_functions()->ERR_get_error(), nullptr)));
        return deepfw::core::nullopt;
    }

    deepfw::cryptography::detail::openssl::get_functions()->PKCS12_free(p12);

    auto internal_x509 = deepfw::cryptography::load_x509_certificate(deepfw::cryptography::encoding::der, deepfw::cryptography::detail::openssl::x509(std::move(x509)).to_der(), status);

    if(!status.has_succedded())
        return deepfw::core::nullopt;

    if(!internal_x509.has_value()) {
        status.set_severity(deepfw::core::result_severity::error);
        status.set_argument("x509", "valor invalido");
        return deepfw::core::nullopt;
    }

    auto type = deepfw::cryptography::detail::openssl::to_type(pkey->type);

    if(!type.has_value()) {
        status.set_severity(deepfw::core::result_severity::error);
        status.set_argument("evp_pkey", "nao foi possivel identificar o tipo");
        return deepfw::core::nullopt;
    }

    auto bytes_evp_pkey = deepfw::cryptography::detail::openssl::evp_pkey(std::move(pkey)).to_der(status);

    if(!status.has_succedded())
        return deepfw::core::nullopt;

    if(bytes_evp_pkey.empty()) {
        status.set_severity(deepfw::core::result_severity::error);
        status.set_argument("bytes_evp_pkey", "nao foi possivel carregar os bytes do evp_pkey");
        return deepfw::core::nullopt;
    }

    auto internal_pkey = deepfw::cryptography::load_evp_private_key(deepfw::cryptography::encoding::der, bytes_evp_pkey, type.value(), status);

    if(!status.has_succedded())
        return deepfw::core::nullopt;

    if(!internal_pkey.has_value()) {
        status.set_severity(deepfw::core::result_severity::error);
        status.set_argument("evp_pkey", "valor invalido");
        return deepfw::core::nullopt;
    }

    std::vector<deepfw::cryptography::x509_certificate> internal_ca;

    int elements_in_ca = sk_X509_num(ca);

    if(elements_in_ca == -1) {
        status.set_severity(deepfw::core::result_severity::error);
        status.set_argument("ca", "numero invalido de elementos");
        status.set_severity(deepfw::core::result_severity::warning);

    } else {

        for(int x = 0; x < elements_in_ca; ++x) {
            auto x509_certificate = deepfw::cryptography::load_x509_certificate(deepfw::cryptography::encoding::der, deepfw::cryptography::detail::openssl::x509(std::move(sk_X509_value(ca, x))).to_der(), status);
            if(!status.has_succedded())
                return deepfw::core::nullopt;

            if(!x509_certificate.has_value()) {
                status.set_severity(deepfw::core::result_severity::error);
                status.set_argument("ca", "naof foi possivel recuperar um ca");
                return deepfw::core::nullopt;
            }

            internal_ca.push_back(x509_certificate.value());
        }

        sk_X509_free(ca);
    }

    deepfw::cryptography::pkcs12 pkcs12;
    deepfw::core::pimpl::construct_data(&pkcs12, std::move(internal_x509.value()), std::move(internal_pkey.value()), std::move(internal_ca));

    return pkcs12;
}

deepfw::cryptography::pkcs12::pkcs12()
{
}

deepfw::cryptography::pkcs12::pkcs12(const deepfw::cryptography::pkcs12 &other)
{
    DEEPFW_D(&other);
    deepfw::core::pimpl::construct_data(this, d);
}

deepfw::cryptography::pkcs12::pkcs12(deepfw::cryptography::pkcs12 &&other)
{
    DEEPFW_D(&other);
    deepfw::core::pimpl::construct_data(this, std::move(d));
}

deepfw::cryptography::pkcs12::~pkcs12()
{
    deepfw::core::pimpl::destruct_data(this);
}

deepfw::cryptography::x509_certificate deepfw::cryptography::pkcs12::get_certificate() const
{
    DEEPFW_D(this);

    return d.certificate_;
}

deepfw::cryptography::evp_private_key deepfw::cryptography::pkcs12::get_evp_private_key() const
{
    DEEPFW_D(this);

    return d.private_key_;
}

std::vector<deepfw::cryptography::x509_certificate> deepfw::cryptography::pkcs12::get_ca() const
{
    DEEPFW_D(this);

    return d.ca_;
}
