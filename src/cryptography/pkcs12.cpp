#include "deep/cryptography/pkcs12.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deep/cryptography/detail/openssl/x509.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"

#include "deep/cryptography/detail/openssl/errors.hpp"

#include "deep/core/adjust_integral.hpp"

namespace {

struct pkcs12_impl
{
    pkcs12_impl(deep::cryptography::x509_certificate &&x, deep::cryptography::evp_private_key &&p, std::vector<deep::cryptography::x509_certificate> &&c)
        : certificate_(std::move(x)),
          private_key_(std::move(p)),
          ca_(std::move(c))
    {
    }

    pkcs12_impl(pkcs12_impl &&other)/* = default;*/
        : certificate_(std::move(other.certificate_)),
          private_key_(std::move(other.private_key_)),
          ca_(std::move(other.ca_))
    {
    }

    pkcs12_impl(const pkcs12_impl &other) /*= default;*/
        : certificate_(other.certificate_),
          private_key_(other.private_key_),
          ca_(other.ca_)
    {
    }

    ~pkcs12_impl() /*= default;*/ {}

    pkcs12_impl &operator=(pkcs12_impl &&other) /*= default;*/
    {
        this->ca_ = std::move(other.ca_);
        this->certificate_ = std::move(other.certificate_);
        this->private_key_ = std::move(other.private_key_);

        return *this;
    }

    pkcs12_impl &operator=(const pkcs12_impl &other) /*= default;*/
    {
        this->ca_ = other.ca_;
        this->certificate_ = other.certificate_;
        this->private_key_ = other.private_key_;

        return *this;
    }

    deep::cryptography::x509_certificate certificate_;
    deep::cryptography::evp_private_key private_key_;
    std::vector<deep::cryptography::x509_certificate> ca_;
};

}

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::cryptography::pkcs12::data
{
    data() : pkcs12_(nullptr) {}
    ~data() {
        if(this->pkcs12_ != nullptr)
            delete this->pkcs12_;
    }

    data(data &&other) noexcept {
        this->pkcs12_ = other.pkcs12_;
        other.pkcs12_ = nullptr;
    }

    data(const data &other) {
        if(other.pkcs12_ == nullptr) {
            this->pkcs12_ = nullptr;
        } else if(other.pkcs12_ != nullptr) {
            this->pkcs12_ = new pkcs12_impl(*other.pkcs12_);
        }
    }

    data(const pkcs12_impl &other) {
        this->pkcs12_ = new pkcs12_impl(other);
    }

    data& operator=(data &&other) noexcept {
        this->pkcs12_ = other.pkcs12_;
        other.pkcs12_ = nullptr;

        return *this;
    }

    data& operator=(const data &other) {
        if(this->pkcs12_ != nullptr) {
            *this->pkcs12_ = *other.pkcs12_;
        } else {
            this->pkcs12_ = new pkcs12_impl(*other.pkcs12_);
        }

        return *this;
    }

    pkcs12_impl * pkcs12_;
};

deep::cryptography::pkcs12 deep::cryptography::pkcs12::from_byte_array(const deep::core::byte_array &bytes_pkcs12, const std::string &password, deep::core::result::stack &rs)
{
#if OPENSSL_VERSION_NUMBER >= 0x1000207fL
    BIO * bio = deep::cryptography::detail::openssl::get_functions()->BIO_new_mem_buf(bytes_pkcs12.data(), deep::core::adjust_integral<int>(bytes_pkcs12.size()));
#else
    deep::core::byte_array nonconst_bytes_pkcs12{bytes_pkcs12.begin(), bytes_pkcs12.end()};
    BIO * bio = deep::cryptography::detail::openssl::get_functions()->BIO_new_mem_buf(nonconst_bytes_pkcs12.data(), deep::core::adjust_integral<int>(nonconst_bytes_pkcs12.size()));
#endif

    if(nullptr == bio) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    PKCS12 * p12 = deep::cryptography::detail::openssl::get_functions()->d2i_PKCS12_bio(bio, nullptr);

    if(p12 == nullptr) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::cryptography::detail::openssl::get_functions()->BIO_free(bio);

    X509 * x509 = nullptr;
    EVP_PKEY * pkey = nullptr;
    STACK_OF(X509) * ca = nullptr;

    if(!deep::cryptography::detail::openssl::get_functions()->PKCS12_parse(p12, password.data(), &pkey, &x509, &ca)) {
        rs = deep::cryptography::detail::openssl::get_result_stack();
        return {};
    }

    deep::cryptography::detail::openssl::get_functions()->PKCS12_free(p12);

    deep::core::byte_array x509_byte_array = deep::cryptography::detail::openssl::x509(std::move(x509)).to_der(rs);
    if(rs.has_failed())
        return {};

    deep::cryptography::x509_certificate internal_x509 = deep::cryptography::x509_certificate::from_byte_array(deep::cryptography::encoding::der, x509_byte_array, rs);

    if(!rs.has_succedded())
        return {};

    deep::cryptography::evp_private_key::type type = deep::cryptography::detail::openssl::to_type(deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_base_id(pkey));

    deep::core::byte_array bytes_evp_pkey = deep::cryptography::detail::openssl::evp_pkey(std::move(pkey)).to_der(rs);

    if(!rs.has_succedded())
        return {};

    deep::cryptography::evp_private_key internal_pkey = deep::cryptography::evp_private_key::from_byte_array(deep::cryptography::encoding::der, bytes_evp_pkey, type, rs);

    if(!rs.has_succedded())
        return {};

    std::vector<deep::cryptography::x509_certificate> internal_ca;

    int elements_in_ca = sk_X509_num(ca);
    if(elements_in_ca > 0) {
        for(int x = 0; x < elements_in_ca; ++x) {
            deep::core::byte_array x509_byte_array = deep::cryptography::detail::openssl::x509(std::move(sk_X509_value(ca, x))).to_der(rs);
            if(rs.has_failed())
                return{};

            deep::cryptography::x509_certificate x509_certificate = deep::cryptography::x509_certificate::from_byte_array(deep::cryptography::encoding::der, x509_byte_array, rs);
            if(!rs.has_succedded())
                return {};

            internal_ca.push_back(x509_certificate);
        }

        sk_X509_free(ca);
    }

    deep::cryptography::pkcs12::data d(pkcs12_impl{std::move(internal_x509), std::move(internal_pkey), std::move(internal_ca)});
    deep::cryptography::pkcs12 pkcs12;
    pkcs12.impl_ = std::move(d);

    return pkcs12;
}

deep::cryptography::pkcs12::pkcs12() /*= default;*/ {}
deep::cryptography::pkcs12::~pkcs12() /*= default;*/ {}
deep::cryptography::pkcs12::pkcs12(deep::cryptography::pkcs12 &&other) /*= default;*/ : impl_(std::move(*other.impl_)) {}
deep::cryptography::pkcs12::pkcs12(const deep::cryptography::pkcs12 &other) /*= default;*/ : impl_(*other.impl_) {}
deep::cryptography::pkcs12& deep::cryptography::pkcs12::operator=(deep::cryptography::pkcs12 &&other) /*= default*/
{
    *this->impl_ = std::move(*other.impl_);
    return *this;
}

deep::cryptography::pkcs12& deep::cryptography::pkcs12::operator=(const deep::cryptography::pkcs12 &other) /*= default*/
{
    *this->impl_ = *other.impl_;
    return *this;
}

deep::cryptography::x509_certificate deep::cryptography::pkcs12::get_certificate() const
{
    return this->impl_->pkcs12_->certificate_;
}

deep::cryptography::evp_private_key deep::cryptography::pkcs12::get_evp_private_key() const
{
    return this->impl_->pkcs12_->private_key_;
}

std::vector<deep::cryptography::x509_certificate> deep::cryptography::pkcs12::get_ca() const
{
    return this->impl_->pkcs12_->ca_;
}
