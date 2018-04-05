#include "deepfw/cryptography/pkcs12.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deepfw/cryptography/detail/openssl/x509.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey.hpp"
#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"

#include "deepfw/cryptography/detail/openssl/errors.hpp"

#include "deepfw/core/adjust_integral.hpp"

namespace  {

struct pkcs12_data {
    deepfw::cryptography::x509_certificate certificate_;
    deepfw::cryptography::evp_private_key private_key_;
    std::vector<deepfw::cryptography::x509_certificate> ca_;
};

}

DEEPFW_DEFINE_PIMPL(deepfw::cryptography::pkcs12, pkcs12_data)

deepfw::cryptography::pkcs12 deepfw::cryptography::pkcs12::from_byte_array(const deepfw::core::byte_array &bytes_pkcs12, const std::string &password, deepfw::core::result_status &rs)
{
#if OPENSSL_VERSION_NUMBER >= 0x1000207fL
    BIO * bio = deepfw::cryptography::detail::openssl::get_functions()->BIO_new_mem_buf(bytes_pkcs12.data(), deepfw::core::adjust_integral<int>(bytes_pkcs12.size()));
#else
    deepfw::core::byte_array nonconst_bytes_pkcs12{bytes_pkcs12.begin(), bytes_pkcs12.end()};
    BIO * bio = deepfw::cryptography::detail::openssl::get_functions()->BIO_new_mem_buf(nonconst_bytes_pkcs12.data(), deepfw::core::adjust_integral<int>(nonconst_bytes_pkcs12.size()));
#endif

    if(nullptr == bio) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return {};
    }

    PKCS12 * p12 = deepfw::cryptography::detail::openssl::get_functions()->d2i_PKCS12_bio(bio, nullptr);

    if(p12 == nullptr) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return {};
    }

    deepfw::cryptography::detail::openssl::get_functions()->BIO_free(bio);

    X509 * x509 = nullptr;
    EVP_PKEY * pkey = nullptr;
    STACK_OF(X509) * ca = nullptr;

    if(!deepfw::cryptography::detail::openssl::get_functions()->PKCS12_parse(p12, password.data(), &pkey, &x509, &ca)) {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
        return {};
    }

    deepfw::cryptography::detail::openssl::get_functions()->PKCS12_free(p12);

    deepfw::core::byte_array x509_byte_array = deepfw::cryptography::detail::openssl::x509(std::move(x509)).to_der(rs);
    if(rs.has_failed())
        return {};

    deepfw::cryptography::x509_certificate internal_x509 = deepfw::cryptography::x509_certificate::from_byte_array(deepfw::cryptography::encoding::der, x509_byte_array, rs);

    if(!rs.has_succedded())
        return {};

    deepfw::cryptography::evp_private_key::type type = deepfw::cryptography::detail::openssl::to_type(pkey->type);

    deepfw::core::byte_array bytes_evp_pkey = deepfw::cryptography::detail::openssl::evp_pkey(std::move(pkey)).to_der(rs);

    if(!rs.has_succedded())
        return {};

    deepfw::cryptography::evp_private_key internal_pkey = deepfw::cryptography::evp_private_key::from_byte_array(deepfw::cryptography::encoding::der, bytes_evp_pkey, type, rs);

    if(!rs.has_succedded())
        return {};

    std::vector<deepfw::cryptography::x509_certificate> internal_ca;

    int elements_in_ca = sk_X509_num(ca);

    // FIXME: [deepfw#25]
    //if(elements_in_ca == -1) {
    //    rs = deepfw::cryptography::detail::openssl::errors::generic;
    //    rs.set_argument("ca", "numero invalido de elementos");
    //
    //} else {

    if(elements_in_ca > 0) {
        for(int x = 0; x < elements_in_ca; ++x) {
            deepfw::core::byte_array x509_byte_array = deepfw::cryptography::detail::openssl::x509(std::move(sk_X509_value(ca, x))).to_der(rs);
            if(rs.has_failed())
                return{};

            deepfw::cryptography::x509_certificate x509_certificate = deepfw::cryptography::x509_certificate::from_byte_array(deepfw::cryptography::encoding::der, x509_byte_array, rs);
            if(!rs.has_succedded())
                return {};

            internal_ca.push_back(x509_certificate);
        }

        sk_X509_free(ca);
    }

    deepfw::cryptography::pkcs12 pkcs12;
    deepfw::core::pimpl::construct_data(&pkcs12, std::move(internal_x509), std::move(internal_pkey), std::move(internal_ca));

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
