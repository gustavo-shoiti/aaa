#include "deepfw/cryptography/cryptographic_hash.hpp"
#include "deepfw/cryptography/detail/openssl/launcher_support.hpp"

class DEEPBASE_CRYPTOGRAPHYLIBRARY_HIDDEN deepfw::cryptography::cryptographic_hash::impl
{
public:
    explicit impl(deepfw::cryptography::cryptographic_hash::algorithm alg);
    impl(const impl &other);
    ~impl();

    void digest_update(const unsigned char *data, unsigned long size);
    deepfw::core::byte_array digest_final();

    deepfw::cryptography::cryptographic_hash::algorithm get_algorithm() const; /* [C++11]: noexcept */

    impl &operator=(const impl &other);

    static const deepfw::cryptography::cryptographic_hash::algorithm DEFAULT_HASH_ALGORITM;

private:
    void create_context(const EVP_MD *md);
    void create_context(const EVP_MD_CTX *c);
    void destroy_context();

    EVP_MD_CTX *ctx_;
    deepfw::cryptography::cryptographic_hash::algorithm algorithm_;
};

const deepfw::cryptography::cryptographic_hash::algorithm
    deepfw::cryptography::cryptographic_hash::cryptographic_hash::impl::DEFAULT_HASH_ALGORITM = deepfw::cryptography::cryptographic_hash::algorithm::sha1;

deepfw::cryptography::cryptographic_hash::cryptographic_hash() : impl_(nullptr)
{
}

deepfw::cryptography::cryptographic_hash::cryptographic_hash(deepfw::cryptography::cryptographic_hash::algorithm alg)
    : impl_(nullptr)
{
    this->reset(alg);
}

deepfw::cryptography::cryptographic_hash::cryptographic_hash(const deepfw::cryptography::cryptographic_hash &other)
    : impl_(nullptr)
{
    if(other.impl_ != nullptr)
        this->impl_ = new deepfw::cryptography::cryptographic_hash::impl(*other.impl_);
}

deepfw::cryptography::cryptographic_hash::~cryptographic_hash()
{
    if(this->impl_ != nullptr) {
        delete this->impl_;
        this->impl_ = nullptr;
    }
}

void deepfw::cryptography::cryptographic_hash::reset()
{
    this->reset(deepfw::cryptography::cryptographic_hash::impl::DEFAULT_HASH_ALGORITM);
}

void deepfw::cryptography::cryptographic_hash::reset(deepfw::cryptography::cryptographic_hash::algorithm alg)
{
    if(this->impl_ != nullptr) {
        delete this->impl_;
        this->impl_ = nullptr;
    }

    this->impl_ = new deepfw::cryptography::cryptographic_hash::impl(alg);
}

void deepfw::cryptography::cryptographic_hash::update(const std::string &str)
{
    this->update(reinterpret_cast<const unsigned char *>(str.c_str()), str.length());
}

void deepfw::cryptography::cryptographic_hash::update(const deepfw::core::byte_array &ba)
{
    this->update(ba.data(), ba.size());
}

void deepfw::cryptography::cryptographic_hash::update(const unsigned char *data, unsigned long size)
{
    if(this->impl_ == nullptr)
        this->reset();

    this->impl_->digest_update(data, size);
}

deepfw::core::byte_array deepfw::cryptography::cryptographic_hash::finish()
{
    if(this->impl_ == nullptr)
        this->reset();

    return this->impl_->digest_final();
}

deepfw::cryptography::cryptographic_hash::algorithm deepfw::cryptography::cryptographic_hash::get_algorithm() const
{
    if(this->impl_ == nullptr)
        return deepfw::cryptography::cryptographic_hash::impl::DEFAULT_HASH_ALGORITM;

    return this->impl_->get_algorithm();
}

/*** impl ***/
deepfw::cryptography::cryptographic_hash::impl::impl(deepfw::cryptography::cryptographic_hash::algorithm alg)
    : ctx_(nullptr),
      algorithm_(alg)
{
    switch(alg) {
    case deepfw::cryptography::cryptographic_hash::algorithm::sha1:
        this->create_context(deepfw::cryptography::detail::openssl::get_functions()->EVP_sha1());
        break;
    }
}

deepfw::cryptography::cryptographic_hash::impl::impl(const deepfw::cryptography::cryptographic_hash::impl &other)
    : ctx_(nullptr),
      algorithm_(other.algorithm_)
{
    this->create_context(other.ctx_);
}

deepfw::cryptography::cryptographic_hash::impl::~impl()
{
    this->destroy_context();
}

void deepfw::cryptography::cryptographic_hash::impl::digest_update(const unsigned char *data, unsigned long size)
{
    if(deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestUpdate(this->ctx_, data, size) != 1) {
        /* FIXME: set error (exception??) */
    }
}

deepfw::core::byte_array deepfw::cryptography::cryptographic_hash::impl::digest_final()
{
    unsigned char data[EVP_MAX_MD_SIZE];
    unsigned int data_size = EVP_MAX_MD_SIZE;

    if(deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestFinal_ex(this->ctx_, data, &data_size) != 1) {
        /* FIXME: set error (exception??) */
        return deepfw::core::byte_array();
    }

    return deepfw::core::byte_array(data, data + data_size);
}

deepfw::cryptography::cryptographic_hash::algorithm deepfw::cryptography::cryptographic_hash::impl::get_algorithm() const
{
    return this->algorithm_;
}

deepfw::cryptography::cryptographic_hash::impl &deepfw::cryptography::cryptographic_hash::impl::operator=(const deepfw::cryptography::cryptographic_hash::impl &other)
{
    this->destroy_context();

    this->algorithm_ = other.algorithm_;
    this->create_context(other.ctx_);

    return *this;
}

void deepfw::cryptography::cryptographic_hash::impl::create_context(const EVP_MD *md)
{
    this->ctx_ = deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_create();

    if(this->ctx_ == nullptr) {
        /* FIXME: set error (exception??) */
    }

    if(deepfw::cryptography::detail::openssl::get_functions()->EVP_DigestInit_ex(this->ctx_, md, nullptr) != 1) {
        /* FIXME: set error (exception??) */
    }
}

void deepfw::cryptography::cryptographic_hash::impl::create_context(const EVP_MD_CTX *c)
{
    if(c == nullptr) {
        this->ctx_ = nullptr;
    } else {
        this->ctx_ = deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_create();

        if(this->ctx_ == nullptr) {
            /* FIXME: set error (exception??) */
        }

        if(deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_copy_ex(this->ctx_, c) != 1) {
            /* FIXME: set error (exception??) */
        }
    }
}

void deepfw::cryptography::cryptographic_hash::impl::destroy_context()
{
    if(this->ctx_ != nullptr) {
        deepfw::cryptography::detail::openssl::get_functions()->EVP_MD_CTX_destroy(this->ctx_);
        this->ctx_ = nullptr;
    }
}
