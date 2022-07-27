#include "deep/cryptography/x509_certificate.hpp"
#include "deep/cryptography/detail/openssl/x509.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/result_category.hpp"

#include "deep/core/adjust_integral.hpp"
#include "deep/core/binary_encoding.hpp"
#include "deep/core/scope_guard.hpp"
#include "deep/core/string_converter.hpp"

namespace  {

std::string oid_to_string(deep::cryptography::x509_certificate::oid oid)
{
    switch (oid) {
    case deep::cryptography::x509_certificate::oid::nome_pj:
        return "2.16.76.1.3.2";
    case deep::cryptography::x509_certificate::oid::cnpj:
        return "2.16.76.1.3.3";
    case deep::cryptography::x509_certificate::oid::dados_pj:
        return "2.16.76.1.3.4";
    case deep::cryptography::x509_certificate::oid::cei_pj:
        return "2.16.76.1.3.7";
    }

    return "OID desconhecido";
}

inline deep::core::datetime asn1_to_datetime(const ASN1_TIME * asn1_time, deep::core::result::stack &rs)
{
    /* para mais informações
     * https://tools.ietf.org/html/rfc5280#section-4.1.2.5
     */

    if(asn1_time == nullptr)
        return {};

    deep::core::date date;
    deep::core::time time;
    const std::string str = reinterpret_cast<const char *>(asn1_time->data); /* pesquisar sobre o tipo do asn1_time->data, seria segura fazer a instrução anterior ??!? */

    unsigned long int dh;

    if (str.size() == 13) {
        if (str[12] != 'Z') {
            rs.assign(deep::cryptography::certificate_result_code::invalid_datetime_t(),  str);
            return {};
        }

        if (deep::core::from_chars(dh, str.data(), 12) != deep::core::converter_status::success) {
            rs.assign(deep::cryptography::certificate_result_code::invalid_datetime_t(),  str);
            return {};
        }

        /* 99 99 99 99 99 99 */
        unsigned short int year = (dh % 1000000000000) / 10000000000;

        if(year >= 50)
            year += 1900;
        else
            year += 2000;

        date.set_year(year);

    } else if (str.size() == 15) {
        if (str[14] != 'Z') {
            rs.assign(deep::cryptography::certificate_result_code::invalid_datetime_t(),  str);
            return {};
        }

        if (deep::core::from_chars(dh, str.data(), 14) != deep::core::converter_status::success) {
            rs.assign(deep::cryptography::certificate_result_code::invalid_datetime_t(),  str);
            return {};
        }

        /* 9999 99 99 99 99 99 */
        date.set_year((dh % 100000000000000) / 1000000000000);

    } else {
        rs.assign(deep::cryptography::certificate_result_code::invalid_datetime_t(),  str);
        return {};
    }

    time.set_second(dh % 100);
    time.set_minute((dh % 10000) / 100);
    time.set_hour((dh % 1000000) / 10000);
    date.set_day((dh % 100000000) / 1000000);
    date.set_month((dh % 10000000000) / 100000000);

    return deep::core::datetime(date, time, 0);
}

inline X509 * X509_from_der(const deep::core::byte_array &byte_array, deep::core::result::stack &rs)
{
    X509 * x509 = nullptr;
    const unsigned char * buffer = byte_array.data();
    const unsigned char * x509_buffer = buffer;

    deep::cryptography::detail::openssl::get_functions()->d2i_X509(&x509, &x509_buffer, deep::core::adjust_integral<int>(byte_array.size()));

    if(x509 == nullptr)
        rs = deep::cryptography::detail::openssl::get_result_stack();

    return x509;
}

inline X509 * X509_from_pem(const deep::core::byte_array &byte_array, deep::core::result::stack &rs)
{
    BIO * bio = deep::cryptography::detail::openssl::get_functions()->BIO_new(deep::cryptography::detail::openssl::get_functions()->BIO_s_mem());
    if(bio == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return nullptr;
    }
    auto sg = deep::core::make_scope_guard([&bio]() { deep::cryptography::detail::openssl::get_functions()->BIO_free(bio); });

    if(deep::cryptography::detail::openssl::get_functions()->BIO_write(bio, byte_array.data(), deep::core::adjust_integral<int>(byte_array.size())) > 0) {

        X509 * x509 = nullptr;
        x509 = deep::cryptography::detail::openssl::get_functions()->PEM_read_bio_X509(bio, &x509, nullptr, nullptr);

        if(x509 == nullptr)
            rs = deep::cryptography::detail::openssl::get_result_stack();

        return x509;

    } else {
        rs = deep::cryptography::detail::openssl::get_result_stack();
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
    deep::core::datetime not_after_;
    deep::core::datetime not_before_;
    std::map<std::string, std::string> other_names_;
};

deep::cryptography::x509_certificate deep::cryptography::x509_certificate::from_byte_array(deep::cryptography::encoding encoding, const deep::core::byte_array &bytes_x509_certificate, deep::core::result::stack &rs)
{
    deep::cryptography::detail::openssl::x509 x509(nullptr);
    switch (encoding) {
    case deep::cryptography::encoding::der:
        x509 = deep::cryptography::detail::openssl::x509(std::move(X509_from_der(bytes_x509_certificate, rs)));
        break;
    case deep::cryptography::encoding::pem:
        x509 = deep::cryptography::detail::openssl::x509(std::move(X509_from_pem(bytes_x509_certificate, rs)));
        break;
    }

    if (rs.has_failed())
        return {};

    deep::cryptography::x509_certificate x509_certificate;
    x509_certificate.impl_->x509_ = std::move(x509);

    x509_certificate.impl_->not_after_ = asn1_to_datetime(x509_certificate.impl_->x509_.get_not_after(), rs);
    if (rs.has_failed())
        return {};

    x509_certificate.impl_->not_before_ = asn1_to_datetime(x509_certificate.impl_->x509_.get_not_before(), rs);
    if (rs.has_failed())
        return {};

    x509_certificate.impl_->other_names_ = x509_certificate.impl_->x509_.parse_other_names(rs);
    if (rs.has_failed())
        return {};

    return x509_certificate;
}

deep::core::byte_array deep::cryptography::x509_certificate::to_byte_array(deep::cryptography::encoding encoding, deep::core::result::stack &rs) const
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
//deep::cryptography::x509_certificate::x509_certificate(deep::cryptography::x509_certificate &&) noexcept = default;
deep::cryptography::x509_certificate::x509_certificate(const deep::cryptography::x509_certificate &) = default;
//deep::cryptography::x509_certificate &deep::cryptography::x509_certificate::operator=(deep::cryptography::x509_certificate &&) noexcept = default;
deep::cryptography::x509_certificate &deep::cryptography::x509_certificate::operator=(const deep::cryptography::x509_certificate &) = default;

deep::core::datetime deep::cryptography::x509_certificate::get_not_after() const
{
    return this->impl_->not_after_;
}

deep::core::datetime deep::cryptography::x509_certificate::get_not_before() const
{
    return this->impl_->not_before_;
}

deep::core::optional<std::string> deep::cryptography::x509_certificate::find_oid(x509_certificate::oid oid) const
{
    auto it = this->impl_->other_names_.find(oid_to_string(oid));
    if (it == this->impl_->other_names_.end())
        return {};

    return it->second;
}
