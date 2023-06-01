#include "deep/launcher/openssl/library_specification.hpp"
#include "deep/launcher/openssl/detail/functions_impl.hpp"

#include "deep/launcher/abstract_library_dependency.hpp"


#include <openssl/conf.h>
#include <openssl/engine.h>
#if OPENSSL_VERSION_NUMBER >= 0x30000000L
#include <openssl/provider.h>
#include "deep/core/show_message_and_exit.hpp"
#endif


class DEEPBASE_LAUNCHEROPENSSL_VISIBILITY_HIDDEN deep::launcher::openssl::library_specification::data final : public deep::launcher::abstract_library_dependency
{
public:
    ~data();

    void global_initialize(deep::core::result::stack &) override;
    void global_finalize() noexcept override;
    void thread_initialize(deep::core::result::stack &) override;
    void thread_finalize() noexcept override;

    deep::launcher::openssl::functions functions_;
#if OPENSSL_VERSION_NUMBER >= 0x30000000L
    OSSL_PROVIDER *deflt_;
    OSSL_PROVIDER *legacy_;
#endif
};

deep::launcher::openssl::library_specification::~library_specification() = default;

deep::launcher::openssl::library_specification &deep::launcher::openssl::library_specification::create_static_instance()
{
    static deep::launcher::openssl::library_specification spec;
    return spec;
}

const deep::launcher::openssl::functions *deep::launcher::openssl::library_specification::get_functions() const noexcept
{
    return &this->impl_->functions_;
}

deep::launcher::openssl::library_specification::library_specification() = default;

/*** internal ***/
deep::launcher::openssl::library_specification::data::~data()
{
}

void deep::launcher::openssl::library_specification::data::global_initialize(deep::core::result::stack &)
{
#define DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(_m_Name) \
    deep::launcher::openssl::detail::functions_data::emplace(this->functions_, #_m_Name, reinterpret_cast<void *>(&::_m_Name))

    /*
    * Por favor, mantenha a lista de funções em ordem alfabetica
    */
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(BIO_free);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(BIO_new);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(BIO_new_mem_buf);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(BIO_number_written);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(BIO_read);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(BIO_s_mem);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(BIO_write);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(CRYPTO_free);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(ERR_error_string);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(ERR_get_error);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_128_cbc);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_128_ofb);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_128_ctr);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_128_ccm);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_128_gcm);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_128_cfb1);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_128_cfb8);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_128_cfb128);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_192_cbc);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_192_ofb);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_192_ctr);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_192_ccm);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_192_gcm);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_192_cfb1);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_192_cfb8);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_192_cfb128);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_256_cbc);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_256_ofb);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_256_ctr);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_256_ccm);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_256_gcm);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_256_cfb1);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_256_cfb8);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_aes_256_cfb128);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CipherInit);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CipherUpdate);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CipherFinal);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CIPHER_CTX_free); // Não estão na documentação da OpenSSL 1.0.2 mas estão no fonte e existem
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CIPHER_CTX_new);  // Não estão na documentação da OpenSSL 1.0.2 mas estão no fonte e existem
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_DigestFinal_ex);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_DigestInit_ex);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_DigestUpdate);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_MD_CTX_copy_ex);

#if OPENSSL_VERSION_NUMBER >= 0x30000000L
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CIPHER_get_key_length);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CIPHER_get_iv_length);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CIPHER_CTX_get_block_size);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_DigestSignUpdate);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_dup);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(ERR_get_error_all);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_get_base_id);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_get_size);
#else
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CIPHER_key_length);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CIPHER_iv_length);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_CIPHER_CTX_block_size);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(DH_free);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(DSA_free);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EC_KEY_free);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(ERR_get_error_line_data);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_get1_DH);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_get1_DSA);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_get1_EC_KEY);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_get1_RSA);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_set1_DH);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_set1_DSA);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_set1_EC_KEY);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_set1_RSA);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(RSA_free);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_size);
#endif

#if OPENSSL_VERSION_NUMBER >= 0x10100000L && OPENSSL_VERSION_NUMBER < 0x30000000L
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_base_id);
#endif

#if OPENSSL_VERSION_NUMBER >= 0x10100000L
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_MD_CTX_new);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_MD_CTX_free);
#else
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_MD_CTX_create);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_MD_CTX_destroy);
#endif

#if OPENSSL_VERSION_NUMBER >= 0x10101000L
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_new_raw_private_key);
#else
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_new_mac_key);
#endif
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_free);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_new);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_PKEY_type);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_sha1);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_sha224);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_sha256);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_sha384);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_sha512);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(PEM_read_bio_PrivateKey);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(PEM_write_bio_PrivateKey);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(PEM_read_bio_X509);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(PEM_write_bio_X509);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(PKCS12_free);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(PKCS12_parse);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(SSL_CTX_use_PrivateKey);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(SSL_CTX_use_certificate);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(X509_dup);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(X509_free);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(d2i_PKCS12_bio);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(d2i_PrivateKey);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(d2i_X509);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(i2d_PrivateKey);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(i2d_X509);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(ERR_error_string_n);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_DigestSignInit);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_DigestSignFinal);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(EVP_MD_CTX_copy);

    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(X509_get_ext_by_NID);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(X509_get_ext_d2i);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(GENERAL_NAME_get0_otherName);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(OBJ_obj2txt);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(ASN1_TYPE_get_octetstring);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(ASN1_STRING_to_UTF8);

    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(X509_get_subject_name);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(X509_NAME_entry_count);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(X509_NAME_get_entry);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(X509_NAME_ENTRY_get_object);
    DEEPLAUNCHER_OPENSSL_ADD_FUNCTION(X509_NAME_ENTRY_get_data);

#undef DEEPLAUNCHER_OPENSSL_ADD_FUNCTION

    ::OPENSSL_load_builtin_modules();
#if OPENSSL_VERSION_NUMBER < 0x30000000L
    ::ENGINE_load_builtin_engines();
#else
    /* https://wiki.openssl.org/index.php/OpenSSL_3.0#Programming_in_OpenSSL_3.0
     * A OpenSSL 3.0 introduziu os conceitos de "library context" e "providers".
     * Algumas funções utilizadas precisam de algoritmos que não são mais
     * recomendados para uso e que são fornecidos pelo "legacy provider".
     * Função           | Algoritmo
     * PKCS12_parse()     RC4
     * */

    /* Load Multiple providers into the default (NULL) library context */
    this->legacy_ = OSSL_PROVIDER_load(nullptr, "legacy");
    if (this->legacy_ == nullptr) {
        deep::core::show_message_and_exit("Falha ao carregar OpenSSL legacy provider", EXIT_FAILURE);
    }
    this->deflt_ = OSSL_PROVIDER_load(nullptr, "default");
    if (this->deflt_ == nullptr) {
        OSSL_PROVIDER_unload(this->legacy_);
        deep::core::show_message_and_exit("Falha ao carregar OpenSSL default provider", EXIT_FAILURE);
    }
#endif

    ::CONF_modules_load_file(nullptr, nullptr, CONF_MFLAGS_DEFAULT_SECTION | CONF_MFLAGS_IGNORE_MISSING_FILE);

    /*
    * Aparentemente o OpenSSL 1.1.0 (e posterior) gerencia a inicialização/finalização
    * automaticamente.
    */
#if OPENSSL_VERSION_NUMBER < 0x10100000L
    ::SSL_load_error_strings();
    ::SSL_library_init();

    ::ERR_load_crypto_strings();
    ::OpenSSL_add_all_algorithms();
#endif
}

void deep::launcher::openssl::library_specification::data::global_finalize() noexcept
{
#if OPENSSL_VERSION_NUMBER < 0x10100000L
    /*
    * A documentação do OpenSSL não é nada clara sobre como trabalhar com threads e nem como
    * "finalizar" a lib. Isso é algo que tem que ser pesquisado melhor. [deep/deeplauncher#2]
    */
    ::EVP_cleanup();
    ::ERR_free_strings();
#endif

#if OPENSSL_VERSION_NUMBER > 0x30000000L
    if (this->legacy_)
        OSSL_PROVIDER_unload(this->legacy_);

    if (this->deflt_)
        OSSL_PROVIDER_unload(this->deflt_);

#endif
    deep::launcher::openssl::detail::functions_data::clear(this->functions_);
}

void deep::launcher::openssl::library_specification::data::thread_initialize(deep::core::result::stack &)
{
}

void deep::launcher::openssl::library_specification::data::thread_finalize() noexcept
{
}
