#include "deep/cryptography/pkcs12.hpp"
#include "deep/cryptography/detail/openssl/launcher_support.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey_type.hpp"
#include "deep/cryptography/detail/openssl/x509.hpp"
#include "deep/cryptography/detail/openssl/evp_pkey.hpp"
#include "deep/cryptography/detail/openssl/get_result_status.hpp"

#include "deep/cryptography/detail/openssl/errors.hpp"

#include "deep/core/adjust_integral.hpp"
#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN pkcs12_data
{
    pkcs12_data(deep::cryptography::x509_certificate &&certificate, deep::cryptography::evp_private_key &&private_key, std::vector<deep::cryptography::x509_certificate> &&ca)
    :   certificate_(certificate),
        private_key_ (private_key),
        ca_(ca)
    { 
    }
    ~pkcs12_data() = default;
    pkcs12_data(pkcs12_data &&) noexcept = default;
    pkcs12_data(const pkcs12_data &) = default;
    pkcs12_data& operator=(pkcs12_data &&) noexcept = default;
    pkcs12_data& operator=(const pkcs12_data &) = default;

    deep::cryptography::x509_certificate certificate_;
    deep::cryptography::evp_private_key private_key_;
    std::vector<deep::cryptography::x509_certificate> ca_;
};

}

struct DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::cryptography::pkcs12::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<pkcs12_data *>;

    static auto &get_storage(deep::cryptography::pkcs12 *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::cryptography::pkcs12 *i) noexcept {
        return i->impl_;
    }
};

deep::cryptography::pkcs12::pkcs12()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::cryptography::pkcs12::pkcs12(const deep::cryptography::pkcs12 &other)
    : pkcs12()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new pkcs12_data(*p_other.get());
    }
}

deep::cryptography::pkcs12::pkcs12(deep::cryptography::pkcs12 &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::cryptography::pkcs12::~pkcs12()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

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
        deep::cryptography::detail::openssl::get_functions()->BIO_free(bio);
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

    if (rs.has_failed())
        return {};

#if OPENSSL_VERSION_NUMBER >= 0x30000000L
    deep::cryptography::evp_private_key::type type = deep::cryptography::detail::openssl::to_type(deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_get_base_id(pkey));
#else
    deep::cryptography::evp_private_key::type type = deep::cryptography::detail::openssl::to_type(deep::cryptography::detail::openssl::get_functions()->EVP_PKEY_base_id(pkey));
#endif

    deep::core::byte_array bytes_evp_pkey = deep::cryptography::detail::openssl::evp_pkey(std::move(pkey)).to_der(rs);

    if (rs.has_failed())
        return {};

    deep::cryptography::evp_private_key internal_pkey = deep::cryptography::evp_private_key::from_byte_array(deep::cryptography::encoding::der, bytes_evp_pkey, type, rs);

    if (rs.has_failed())
        return {};

    std::vector<deep::cryptography::x509_certificate> internal_ca;

    int elements_in_ca = sk_X509_num(ca);
    if(elements_in_ca > 0) {
        for(int x = 0; x < elements_in_ca; ++x) {
            deep::core::byte_array x509_byte_array = deep::cryptography::detail::openssl::x509(std::move(sk_X509_value(ca, x))).to_der(rs);
            if(rs.has_failed())
                return{};

            deep::cryptography::x509_certificate x509_certificate = deep::cryptography::x509_certificate::from_byte_array(deep::cryptography::encoding::der, x509_byte_array, rs);
            if (rs.has_failed())
                return {};

            internal_ca.push_back(x509_certificate);
        }

        sk_X509_free(ca);
    }

    deep::cryptography::pkcs12 pkcs12;
    auto &p = deep::core::pimpl::get(&pkcs12);
    if (p == nullptr)
        p = new pkcs12_data({std::move(internal_x509), std::move(internal_pkey), std::move(internal_ca)});

    return pkcs12;
}

deep::cryptography::x509_certificate deep::cryptography::pkcs12::get_certificate() const
{
    auto &p = deep::core::pimpl::get(this);

    return p->certificate_;
}

deep::cryptography::evp_private_key deep::cryptography::pkcs12::get_evp_private_key() const
{
    auto &p = deep::core::pimpl::get(this);

    return p->private_key_;
}

std::vector<deep::cryptography::x509_certificate> deep::cryptography::pkcs12::get_ca() const
{
    auto &p = deep::core::pimpl::get(this);

    return p->ca_;
}

deep::cryptography::pkcs12 &deep::cryptography::pkcs12::operator=(const deep::cryptography::pkcs12&other)
{
    deep::cryptography::pkcs12(other).swap(*this);
    return *this;
}

deep::cryptography::pkcs12 &deep::cryptography::pkcs12::operator=(deep::cryptography::pkcs12&&other) noexcept
{
    deep::cryptography::pkcs12(std::move(other)).swap(*this);
    return *this;
}

void deep::cryptography::pkcs12::swap(deep::cryptography::pkcs12&other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
    
