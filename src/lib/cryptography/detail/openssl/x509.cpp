#include "deep/cryptography/detail/openssl/x509.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"
#include "deep/cryptography/detail/openssl/errors.hpp"

#include "deep/core/binary_encoding.hpp"
#include "deep/core/scope_guard.hpp"

namespace {

/* Infelizmente ainda utilizamos o Xenial (27/07/2022) */
#if OPENSSL_VERSION_NUMBER < 0x101000d0L
    ASN1_STRING *deep_cryptography_detail_openssl_x509_get_string_from_type(const ASN1_TYPE *type)
#else
    const ASN1_STRING *deep_cryptography_detail_openssl_x509_get_string_from_type(const ASN1_TYPE *type)
#endif
{
    switch (type->type) {
    case V_ASN1_PRINTABLESTRING:
        return type->value.printablestring;

    case V_ASN1_BMPSTRING:
        return type->value.bmpstring;

    case V_ASN1_IA5STRING:
        return type->value.ia5string;

    case V_ASN1_NUMERICSTRING:
        return type->value.asn1_string;

    case V_ASN1_T61STRING:
        static_assert(V_ASN1_TELETEXSTRING == V_ASN1_T61STRING, "");
        return type->value.t61string;

    case V_ASN1_UNIVERSALSTRING:
        return type->value.universalstring;

    case V_ASN1_UTF8STRING:
        return type->value.utf8string;

    case V_ASN1_VISIBLESTRING:
        return type->value.visiblestring;
    }

    return nullptr;
}
    
}

deep::cryptography::detail::openssl::x509::x509(X509 *&&temp_x509) noexcept
{
    this->x509_ptr_ = temp_x509;
    temp_x509 = nullptr;
}

deep::cryptography::detail::openssl::x509::~x509()
{
    if(this->x509_ptr_ != nullptr)
        deep::cryptography::detail::openssl::get_functions()->X509_free(this->x509_ptr_);
}

deep::cryptography::detail::openssl::x509::x509(deep::cryptography::detail::openssl::x509 &&other) noexcept
{
    this->x509_ptr_ = other.x509_ptr_;
    other.x509_ptr_ = nullptr;
}

deep::cryptography::detail::openssl::x509::x509(const deep::cryptography::detail::openssl::x509 &other) noexcept
{
    if(other.x509_ptr_ != nullptr)
        this->x509_ptr_ = deep::cryptography::detail::openssl::get_functions()->X509_dup(other.x509_ptr_);
    else
        this->x509_ptr_ = nullptr;
}

deep::cryptography::detail::openssl::x509& deep::cryptography::detail::openssl::x509::operator=(deep::cryptography::detail::openssl::x509 &&other) noexcept
{
    this->x509_ptr_ = other.x509_ptr_;
    other.x509_ptr_ = nullptr;
    return *this;
}

deep::cryptography::detail::openssl::x509& deep::cryptography::detail::openssl::x509::operator=(const deep::cryptography::detail::openssl::x509 &other) noexcept
{
    if(other.x509_ptr_ != nullptr) {
        this->x509_ptr_ = deep::cryptography::detail::openssl::get_functions()->X509_dup(other.x509_ptr_);

    } else if(this->x509_ptr_ != nullptr) {
        deep::cryptography::detail::openssl::get_functions()->X509_free(this->x509_ptr_);
        this->x509_ptr_ = nullptr;
    }

    return *this;
}

deep::core::byte_array deep::cryptography::detail::openssl::x509::to_der(deep::core::result::stack &rs) const
{
    unsigned char * buffer = nullptr;
    unsigned char ** x509_buffer = &buffer;

    if(this->x509_ptr_ == nullptr) {
        rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                      {"openssl_invalid_value", "o atributo interno x509_ptr_ tem o valor nullptr"},
                      {"deepbase_cryptography_function", "deep::cryptography::detail::openssl::x509::to_der(deep::core::result::stack &)"}
                  });

        return {};
    }

    int size = deep::cryptography::detail::openssl::get_functions()->i2d_X509(this->x509_ptr_, x509_buffer);

    if(size == 0) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::core::byte_array der(&x509_buffer[0][0], &x509_buffer[0][size]);
    deep::cryptography::detail::openssl::get_functions()->OPENSSL_free(buffer);

    return der;
}

deep::core::byte_array deep::cryptography::detail::openssl::x509::to_pem(deep::core::result::stack &rs) const
{
    if(this->x509_ptr_ == nullptr){
        rs.assign(deep::cryptography::detail::openssl::errors::generic_t(), std::unordered_map<std::string, std::string>{
                {"openssl_invalid_value", "o atributo interno x509_ptr_ tem o valor nullptr"},
                {"deepbase_cryptography_function", "deep::cryptography::detail::openssl::x509::to_pem(deep::core::result::stack &)"}
        });

        return {};
    }

    BIO * bio = deep::cryptography::detail::openssl::get_functions()->BIO_new(deep::cryptography::detail::openssl::get_functions()->BIO_s_mem());

    if(bio == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    if(0 == deep::cryptography::detail::openssl::get_functions()->PEM_write_bio_X509(bio, this->x509_ptr_)) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        deep::cryptography::detail::openssl::get_functions()->BIO_free(bio);
        return {};
    }

    deep::core::byte_array pem;

    pem.assign(deep::cryptography::detail::openssl::get_functions()->BIO_number_written(bio), 0);

    const int bytes_written = deep::cryptography::detail::openssl::get_functions()->BIO_read(bio, pem.data(), deep::core::adjust_integral<int>(pem.size()));

    deep::cryptography::detail::openssl::get_functions()->BIO_free(bio);

    if(bytes_written < 1) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    pem.resize(deep::core::adjust_integral<std::size_t>(bytes_written));

    return pem;
}

const ASN1_TIME * deep::cryptography::detail::openssl::x509::get_not_after() const
{
    if(this->x509_ptr_ == nullptr)
        return nullptr;

    /* https://www.openssl.org/docs/man1.1.0/crypto/X509_CRL_set1_lastUpdate.html
     * X509_get_notBefore() and X509_get_notAfter() were deprecated in OpenSSL 1.1.0
    */
    return X509_get_notAfter(this->x509_ptr_);
}

const ASN1_TIME * deep::cryptography::detail::openssl::x509::get_not_before() const
{
    if(this->x509_ptr_ == nullptr)
        return nullptr;

    /* https://www.openssl.org/docs/man1.1.0/crypto/X509_CRL_set1_lastUpdate.html
     * X509_get_notBefore() and X509_get_notAfter() were deprecated in OpenSSL 1.1.0
    */
    return X509_get_notBefore(this->x509_ptr_);
}

std::map<std::string, std::string> deep::cryptography::detail::openssl::x509::parse_other_names(deep::core::result::stack &rs)
{
    if (deep::cryptography::detail::openssl::get_functions()->X509_get_ext_by_NID(this->x509_ptr_, NID_subject_alt_name, -1) == -1)
        return {};

    auto *subject_alt_names = static_cast<STACK_OF(GENERAL_NAME) *>(deep::cryptography::detail::openssl::get_functions()->X509_get_ext_d2i(
            this->x509_ptr_, NID_subject_alt_name, nullptr, nullptr));
    if (subject_alt_names == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    auto general_name_guard = deep::core::make_scope_guard([&]() {
        sk_GENERAL_NAME_pop_free(subject_alt_names, GENERAL_NAME_free);
    });

    std::map<std::string, std::string> other_names;
    int san_number = sk_GENERAL_NAME_num(subject_alt_names);
    for (auto index = 0; index < san_number; ++index) {
        GENERAL_NAME *subject_alt_name = sk_GENERAL_NAME_value(subject_alt_names, index);
        if (subject_alt_name == nullptr) {
            rs = deep::cryptography::detail::openssl::get_result_stack();
            return {};
        }

        if (subject_alt_name->type == GEN_OTHERNAME) {
            ASN1_OBJECT *id = nullptr;
            ASN1_TYPE *value = nullptr;
            if (!deep::cryptography::detail::openssl::get_functions()->GENERAL_NAME_get0_otherName(subject_alt_name, &id, &value)) {
                rs = deep::cryptography::detail::openssl::get_result_stack();
                return {};
            }

            char id_buffer[64]{};
            int size = deep::cryptography::detail::openssl::get_functions()->OBJ_obj2txt(id_buffer, sizeof(id_buffer), id, 1);
            if (size == -1) {
                rs = deep::cryptography::detail::openssl::get_result_stack();
                return {};
            }

            if (value->type == V_ASN1_OCTET_STRING) {
                unsigned char data[512]{};
                if (deep::cryptography::detail::openssl::get_functions()->ASN1_TYPE_get_octetstring(value, data, sizeof(data)) == -1) {
                    rs = deep::cryptography::detail::openssl::get_result_stack();
                    return {};
                }

                if (!other_names.insert({std::string(id_buffer, size), std::string(reinterpret_cast<const char *>(data))}).second) {
                    rs.assign(deep::cryptography::detail::openssl::errors::generic_t(),
                              std::unordered_map<std::string, std::string>{{"message", "Other Name duplicado"},
                                                                           {"oid", id_buffer}});
                    return {};
                }

            } else {
                auto str_value = deep_cryptography_detail_openssl_x509_get_string_from_type(value);
                if (str_value == nullptr)
                    continue;

                unsigned char *data = nullptr;
                if (deep::cryptography::detail::openssl::get_functions()->ASN1_STRING_to_UTF8(&data, str_value) < 0) {
                    rs = deep::cryptography::detail::openssl::get_result_stack();
                    return {};
                }

                auto data_guard = deep::core::make_scope_guard([&]() {
                    OPENSSL_free(data);
                });

                if (!other_names.insert({std::string(id_buffer, size), std::string(reinterpret_cast<const char *>(data))}).second) {
                    rs.assign(deep::cryptography::detail::openssl::errors::generic_t(),
                              std::unordered_map<std::string, std::string>{{"message", "Other Name duplicado"},
                                                                           {"oid", id_buffer}});
                    return {};
                }
            }
        }
    }

    return other_names;
}
