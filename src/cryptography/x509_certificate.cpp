#include "deepfw/cryptography/x509_certificate.hpp"
#include "deepfw/cryptography/detail/openssl/x509.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"
#include "deepfw/cryptography/detail/openssl/get_result_status.hpp"

#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/binary_encoding.hpp"

#include <regex>

namespace  {

inline deepfw::core::datetime asn1_to_datetime(ASN1_TIME* asn1_time /*, deepfw::core::result_status &rs*/ )
{
    /* para mais informações
     * https://tools.ietf.org/html/rfc5280#section-4.1.2.5
     */

    deepfw::core::date date;
    deepfw::core::time time;
    const std::string str = reinterpret_cast<const char *>(asn1_time->data); /* pesquisar sobre o tipo do asn1_time->data, seria segura fazer a instrução anterior ??!? */

    std::smatch match;
    std::regex expression("^([0-9]{2}|[0-9]{4})([0-9]{2})([0-9]{2})([0-9]{2})([0-9]{2})([0-9]{2})Z$");
    if(!std::regex_match(str, match, expression)) {
        //error = make_error_condition(deepfw::cryptography::detail::autenticate_errors::ValidityError);
        return {};
    }

    /* https://tools.ietf.org/html/rfc5280#section-4.1.2.5.1 */
    /* https://tools.ietf.org/html/rfc5280#section-4.1.2.5.2 */

    if (asn1_time->type == V_ASN1_UTCTIME) {
        unsigned short int year = deepfw::core::string_to_integral<unsigned short int>(match[1].str());

        if(year >= 50)
            year += 1900;
        else
            year += 2000;

        date.set_year(year);
    }

    else if (asn1_time->type == V_ASN1_GENERALIZEDTIME) {
        date.set_year(deepfw::core::string_to_integral<unsigned short int>(match[1].str()));
    }

    date.set_month(deepfw::core::string_to_integral<unsigned char>(match[2].str()));
    date.set_day(deepfw::core::string_to_integral<unsigned char>(match[3].str()));
    time.set_hour(deepfw::core::string_to_integral<unsigned char>(match[4].str()));
    time.set_minute(deepfw::core::string_to_integral<unsigned char>(match[5].str()));
    time.set_second(deepfw::core::string_to_integral<unsigned char>(match[6].str()));

    return deepfw::core::datetime(date, time, 0);
}

inline X509 * X509_from_der(const deepfw::core::byte_array &byte_array, deepfw::core::result_status &rs)
{
    X509 * x509 = nullptr;
    const unsigned char * buffer = byte_array.data();
    const unsigned char * x509_buffer = buffer;

    deepfw::cryptography::detail::openssl::get_functions()->d2i_X509(&x509, &x509_buffer, deepfw::core::adjust_integral<int>(byte_array.size()));

    if(x509 == nullptr)
        rs = deepfw::cryptography::detail::openssl::get_result_status();

    return x509;
}

inline X509 * X509_from_pem(const deepfw::core::byte_array &byte_array, deepfw::core::result_status &rs)
{
    BIO * bio = nullptr;
    if(deepfw::cryptography::detail::openssl::get_functions()->BIO_write(bio, byte_array.data(), deepfw::core::adjust_integral<int>(byte_array.size())) > 0) {

        X509 * x509 = nullptr;
        x509 = deepfw::cryptography::detail::openssl::get_functions()->PEM_read_bio_X509(bio, &x509, nullptr, nullptr);

        if(x509 == nullptr)
            rs = deepfw::cryptography::detail::openssl::get_result_status();

        deepfw::cryptography::detail::openssl::get_functions()->BIO_free(bio);

        return x509;

    } else {
        rs = deepfw::cryptography::detail::openssl::get_result_status();
    }

    return nullptr;
}

}

DEEPFW_DEFINE_PIMPL(deepfw::cryptography::x509_certificate, deepfw::cryptography::detail::openssl::x509)

deepfw::cryptography::x509_certificate deepfw::cryptography::x509_certificate::from_byte_array(deepfw::cryptography::encoding encoding, const deepfw::core::byte_array &bytes_x509_certificate, deepfw::core::result_status &rs)
{
    X509 * x509 = nullptr;

    switch(encoding) {
    case deepfw::cryptography::encoding::der: x509 = X509_from_der(bytes_x509_certificate, rs); break;
    case deepfw::cryptography::encoding::pem: x509 = X509_from_pem(bytes_x509_certificate, rs); break;
    }

    if(rs.has_failed())
        return {};

    deepfw::cryptography::x509_certificate x509_certificate;
    deepfw::core::pimpl::construct_data(&x509_certificate, std::move(x509));

    return x509_certificate;
}

deepfw::core::byte_array deepfw::cryptography::x509_certificate::to_byte_array(deepfw::cryptography::encoding encoding, deepfw::core::result_status &rs) const
{
    switch(encoding) {
    case deepfw::cryptography::encoding::der:
        return deepfw::core::pimpl::get_data(this).to_der(rs);

    case deepfw::cryptography::encoding::pem:
        return deepfw::core::pimpl::get_data(this).to_pem(rs);
    }

    // unreachable
    return {};
}

deepfw::cryptography::x509_certificate::x509_certificate()
{
}

deepfw::cryptography::x509_certificate::~x509_certificate()
{
    deepfw::core::pimpl::destruct_data(this);
}

deepfw::cryptography::x509_certificate::x509_certificate(const deepfw::cryptography::x509_certificate &other)
{
    DEEPFW_D(&other);
    deepfw::core::pimpl::construct_data(this, deepfw::cryptography::detail::openssl::get_functions()->X509_dup(d.get()));
}

deepfw::cryptography::x509_certificate::x509_certificate(deepfw::cryptography::x509_certificate &&other)
{
    DEEPFW_D(&other);
    deepfw::core::pimpl::construct_data(this, deepfw::cryptography::detail::openssl::get_functions()->X509_dup(d.get()));
}

deepfw::core::datetime deepfw::cryptography::x509_certificate::get_not_after()
{
    DEEPFW_D(this);
    return asn1_to_datetime(X509_get_notAfter(d.get()));
}

deepfw::core::datetime deepfw::cryptography::x509_certificate::get_not_before()
{
    DEEPFW_D(this);
    return asn1_to_datetime(X509_get_notBefore(d.get()));
}
