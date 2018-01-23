#include "deepfw/cryptography/x509_certificate.hpp"
#include "deepfw/cryptography/detail/openssl/x509.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"

#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/binary_encoding.hpp"

#include <regex>

namespace  {

inline deepfw::core::datetime asn1_to_datetime(ASN1_TIME* asn1_time)
{
    /* para mais informações
     * https://tools.ietf.org/html/rfc5280#section-4.1.2.5
     */

    deepfw::core::date date;
    deepfw::core::time time;
    const std::string str = reinterpret_cast<const char *>(asn1_time->data);

    std::smatch match;
    std::regex expression("^([0-9]{2}|[0-9]{4})([0-9]{2})([0-9]{2})([0-9]{2})([0-9]{2})([0-9]{2})Z$");
    if(!std::regex_match(str, match, expression)) {
        //error = make_error_condition(deepfw::cryptography::detail::autenticate_errors::ValidityError);
        return {};
    }

    /* https://tools.ietf.org/html/rfc5280#section-4.1.2.5.1 */
    /* https://tools.ietf.org/html/rfc5280#section-4.1.2.5.2 */

    if (asn1_time->type == V_ASN1_UTCTIME) {
        unsigned short int year = deepfw::core::adjust_integral<unsigned short int>(std::stoi(match[1].str()));

        if(year >= 50)
            year += 1900;
        else
            year += 2000;

        date.set_year(deepfw::core::adjust_integral<unsigned short int>(year));
    }

    else if (asn1_time->type == V_ASN1_GENERALIZEDTIME) {
        date.set_year(deepfw::core::adjust_integral<unsigned short int>(std::stoi(match[1].str())));
    }

    date.set_month(deepfw::core::adjust_integral<unsigned char>(std::stoi(match[2].str())));
    date.set_day(deepfw::core::adjust_integral<unsigned char>(std::stoi(match[3].str())));
    time.set_hour(deepfw::core::adjust_integral<unsigned char>(std::stoi(match[4].str())));
    time.set_minute(deepfw::core::adjust_integral<unsigned char>(std::stoi(match[5].str())));
    time.set_second(deepfw::core::adjust_integral<unsigned char>(std::stoi(match[6].str())));

    return deepfw::core::datetime(date, time, 0);
}


inline X509 * X509_from_der(const deepfw::core::byte_array &byte_array)
{
    X509 * x509 = nullptr;
    const unsigned char * buffer = byte_array.data();
    const unsigned char * x509_buffer = buffer;

    deepfw::cryptography::detail::openssl::get_functions()->d2i_X509(&x509, &x509_buffer, deepfw::core::adjust_integral<int>(byte_array.size()));

    return x509;
}

inline X509 * X509_from_pem(const deepfw::core::byte_array &byte_array)
{
    BIO * bio = nullptr;

    if(deepfw::cryptography::detail::openssl::get_functions()->BIO_write(bio, byte_array.data(), deepfw::core::adjust_integral<int>(byte_array.size())) > 0) {

        X509 * x509 = nullptr;
        x509 = deepfw::cryptography::detail::openssl::get_functions()->PEM_read_bio_X509(bio, &x509, nullptr, nullptr);

        deepfw::cryptography::detail::openssl::get_functions()->BIO_free(bio);

        return x509;
    }

    return nullptr;
}

}

DEEPFW_DEFINE_PIMPL(deepfw::cryptography::x509_certificate, deepfw::cryptography::detail::openssl::x509)

deepfw::core::optional<deepfw::cryptography::x509_certificate> deepfw::cryptography::load_x509_certificate(deepfw::cryptography::encoding encoding, const deepfw::core::byte_array &bytes_x509_certificate, deepfw::core::result_status &status)
{
    X509 * x509 = nullptr;

    switch(encoding) {
    case deepfw::cryptography::encoding::der: x509 = X509_from_der(bytes_x509_certificate); break;
    case deepfw::cryptography::encoding::pem: x509 = X509_from_pem(bytes_x509_certificate); break;
    }

    if(x509 == nullptr) {
        status.set_severity(deepfw::core::result_severity::error);
        status.set_argument("x509", "nao foi possivel transformar byte_array para um x509, openssl: " + std::string(deepfw::cryptography::detail::openssl::get_functions()->ERR_error_string(deepfw::cryptography::detail::openssl::get_functions()->ERR_get_error(), nullptr)));
        return deepfw::core::nullopt;
    }

    deepfw::cryptography::x509_certificate x509_certificate;
    deepfw::core::pimpl::construct_data(&x509_certificate, std::move(x509));

    return x509_certificate;
}

deepfw::core::optional<deepfw::core::byte_array> deepfw::cryptography::save_x509_certificate(deepfw::cryptography::encoding encoding, const deepfw::cryptography::x509_certificate &x509_certificate, deepfw::core::result_status &)
{
    switch(encoding) {
    case deepfw::cryptography::encoding::der:
        return deepfw::core::pimpl::get_data(&x509_certificate).to_der();

    case deepfw::cryptography::encoding::pem:
        return deepfw::core::pimpl::get_data(&x509_certificate).to_pem();
    }

    return deepfw::core::nullopt;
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
