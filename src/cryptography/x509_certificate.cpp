#include "deep/cryptography/x509_certificate.hpp"
#include "deep/cryptography/detail/openssl/x509.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"

#include "deep/core/adjust_integral.hpp"
#include "deep/core/binary_encoding.hpp"
#include "deep/core/integral.hpp"

#include <regex>

namespace  {

inline deep::core::datetime asn1_to_datetime(const ASN1_TIME * asn1_time, deep::core::result::status &rs)
{
    /* para mais informações
     * https://tools.ietf.org/html/rfc5280#section-4.1.2.5
     */

    if(asn1_time == nullptr)
        return {};

    deep::core::date date;
    deep::core::time time;
    const std::string str = reinterpret_cast<const char *>(asn1_time->data); /* pesquisar sobre o tipo do asn1_time->data, seria segura fazer a instrução anterior ??!? */

    std::smatch match;
    std::regex expression("^([0-9]{2}|[0-9]{4})([0-9]{2})([0-9]{2})([0-9]{2})([0-9]{2})([0-9]{2})Z$");
    if(!std::regex_match(str, match, expression)) {
        //error = make_error_condition(deep::cryptography::detail::autenticate_errors::ValidityError);
        return {};
    }

    /* https://tools.ietf.org/html/rfc5280#section-4.1.2.5.1 */
    /* https://tools.ietf.org/html/rfc5280#section-4.1.2.5.2 */

    if (asn1_time->type == V_ASN1_UTCTIME) {
        unsigned short int year = deep::core::string_to_integral<unsigned short int>(match[1].str(), rs);
        if(rs.has_failed())
            return {};

        if(year >= 50)
            year += 1900;
        else
            year += 2000;

        date.set_year(year);
    }

    else if (asn1_time->type == V_ASN1_GENERALIZEDTIME) {
        date.set_year(deep::core::string_to_integral<unsigned short int>(match[1].str(), rs));
        if(rs.has_failed())
            return {};
    }

    unsigned char month = deep::core::string_to_integral<unsigned char>(match[2].str(), rs);
    if(rs.has_failed())
        return {};

    unsigned char day = deep::core::string_to_integral<unsigned char>(match[3].str(), rs);
    if(rs.has_failed())
        return {};

    unsigned char hour = deep::core::string_to_integral<unsigned char>(match[4].str(), rs);
    if(rs.has_failed())
        return {};

    unsigned char minute = deep::core::string_to_integral<unsigned char>(match[5].str(), rs);
    if(rs.has_failed())
        return {};

    unsigned char second = deep::core::string_to_integral<unsigned char>(match[6].str(), rs);
    if(rs.has_failed())
        return {};

    date.set_month(month);
    date.set_day(day);
    time.set_hour(hour);
    time.set_minute(minute);
    time.set_second(second);

    return deep::core::datetime(date, time, 0);
}

inline X509 * X509_from_der(const deep::core::byte_array &byte_array, deep::core::result::status &rs)
{
    X509 * x509 = nullptr;
    const unsigned char * buffer = byte_array.data();
    const unsigned char * x509_buffer = buffer;

    deep::cryptography::detail::openssl::get_functions()->d2i_X509(&x509, &x509_buffer, deep::core::adjust_integral<int>(byte_array.size()));

    if(x509 == nullptr)
        rs = deep::cryptography::detail::openssl::get_result_status();

    return x509;
}

inline X509 * X509_from_pem(const deep::core::byte_array &byte_array, deep::core::result::status &rs)
{
    BIO * bio = nullptr;
    if(deep::cryptography::detail::openssl::get_functions()->BIO_write(bio, byte_array.data(), deep::core::adjust_integral<int>(byte_array.size())) > 0) {

        X509 * x509 = nullptr;
        x509 = deep::cryptography::detail::openssl::get_functions()->PEM_read_bio_X509(bio, &x509, nullptr, nullptr);

        if(x509 == nullptr)
            rs = deep::cryptography::detail::openssl::get_result_status();

        deep::cryptography::detail::openssl::get_functions()->BIO_free(bio);

        return x509;

    } else {
        rs = deep::cryptography::detail::openssl::get_result_status();
    }

    return nullptr;
}

}

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::cryptography::x509_certificate::data
{
    data() : x509_(nullptr) {}
    ~data() = default;

    data(data &&) noexcept = default;
    data(const data &) = default;
    data& operator=(data &&) noexcept = default;
    data& operator=(const data &) = default;

    deep::cryptography::detail::openssl::x509 x509_;
};

deep::cryptography::x509_certificate deep::cryptography::x509_certificate::from_byte_array(deep::cryptography::encoding encoding, const deep::core::byte_array &bytes_x509_certificate, deep::core::result::status &rs)
{
    deep::cryptography::detail::openssl::x509 x509(nullptr);

    switch(encoding) {
    case deep::cryptography::encoding::der: x509 = deep::cryptography::detail::openssl::x509(std::move(X509_from_der(bytes_x509_certificate, rs))); break;
    case deep::cryptography::encoding::pem: x509 = deep::cryptography::detail::openssl::x509(std::move(X509_from_pem(bytes_x509_certificate, rs))); break;
    }

    if(rs.has_failed())
        return {};

    deep::cryptography::x509_certificate x509_certificate;
    x509_certificate.impl_->x509_ = std::move(x509);

    return x509_certificate;
}

deep::core::byte_array deep::cryptography::x509_certificate::to_byte_array(deep::cryptography::encoding encoding, deep::core::result::status &rs) const
{
    switch(encoding) {
    case deep::cryptography::encoding::der:
        return this->impl_->x509_.to_der(rs);

    case deep::cryptography::encoding::pem:
        return this->impl_->x509_.to_pem(rs);
    }

    // unreachable
    return {};
}

deep::cryptography::x509_certificate::x509_certificate() = default;
deep::cryptography::x509_certificate::~x509_certificate() = default;
deep::cryptography::x509_certificate::x509_certificate(deep::cryptography::x509_certificate &&) noexcept = default;
deep::cryptography::x509_certificate::x509_certificate(const deep::cryptography::x509_certificate &) = default;
deep::cryptography::x509_certificate &deep::cryptography::x509_certificate::operator=(deep::cryptography::x509_certificate &&) noexcept = default;
deep::cryptography::x509_certificate &deep::cryptography::x509_certificate::operator=(const deep::cryptography::x509_certificate &) = default;

deep::core::datetime deep::cryptography::x509_certificate::get_not_after(deep::core::result::status &rs) const
{
    return asn1_to_datetime(this->impl_->x509_.get_not_after(), rs);
}

deep::core::datetime deep::cryptography::x509_certificate::get_not_before(deep::core::result::status &rs) const
{
    return asn1_to_datetime(this->impl_->x509_.get_not_before(), rs);
}
