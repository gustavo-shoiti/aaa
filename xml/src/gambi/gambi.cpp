#include "deepfw/xml/gambi/gambi.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/text.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

#include "deepfw/cryptography/cryptographic_hash.hpp"
#include "deepfw/cryptography/detail/openssl/evp_pkey_type.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/binary_encoding.hpp"
#include "deepfw/core/adjust_integral.hpp"

#include <libxml/c14n.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>

#include <openssl/bio.h>
#include <openssl/pkcs12.h>

#include <cstring>

namespace {

template <typename T> struct internal_node_data_getter;

template <>
struct internal_node_data_getter<deepfw::xml::detail::node_storage> {
    static inline deepfw::xml::detail::node_storage &get(deepfw::xml::node &n) {
        return *reinterpret_cast<deepfw::xml::detail::node_storage *>(deepfw::xml::gambi::get_internal_data(n, 1));
    }

    /* Se der alguma falha de segmentação por aqui verifique se não é por causa do const_cast :) */
    static inline const deepfw::xml::detail::node_storage &get(const deepfw::xml::node &n) {
        return *reinterpret_cast<deepfw::xml::detail::node_storage *>(deepfw::xml::gambi::get_internal_data(const_cast<deepfw::xml::node &>(n), 1));
    }
};

template <>
struct internal_node_data_getter<deepfw::xml::detail::backend_context> {
    static inline deepfw::xml::detail::backend_context &get(deepfw::xml::node &n) {
        return *reinterpret_cast<deepfw::xml::detail::backend_context *>(deepfw::xml::gambi::get_internal_data(n, 2));
    }

    /* Se der alguma falha de segmentação por aqui verifique se não é por causa do const_cast :) */
    static inline const deepfw::xml::detail::backend_context &get(const deepfw::xml::node &n) {
        return *reinterpret_cast<deepfw::xml::detail::backend_context *>(deepfw::xml::gambi::get_internal_data(const_cast<deepfw::xml::node &>(n), 1));
    }
};

struct deepfw_gambi_nodeset {
    xmlNodeSet *include_;
    xmlNodeSet *exclude_;
};

class deepfw_gambi_private_key
{
    deepfw_gambi_private_key(const deepfw_gambi_private_key &);
    deepfw_gambi_private_key &operator=(const deepfw_gambi_private_key &);

public:
    deepfw_gambi_private_key() : key_(nullptr) {}
    ~deepfw_gambi_private_key() {
        if(this->key_ != nullptr)
            EVP_PKEY_free(this->key_);
    }

    void set_ptr(EVP_PKEY *pkey) {
        if(this->key_ != nullptr)
            EVP_PKEY_free(this->key_);

        this->key_ = pkey;
    }

    EVP_PKEY *get_ptr() const {
        return this->key_;
    }

private:
    EVP_PKEY *key_;
};

class deepfw_gambi_signature_tree
{
public:

    inline deepfw_gambi_signature_tree(deepfw::xml::element * root_element)
    {
        this->signature_element_ = new deepfw::xml::element("Signature");
        {
            /* <Signature> */
            this->signed_info_element_ = new deepfw::xml::element("SignedInfo");
            {
                /* <SignedInfo> */
                deepfw::xml::element c14n_method("CanonicalizationMethod");

                /* <CanonicalizationMethod> */
                c14n_method.set_attribute(deepfw::xml::attribute("Algorithm", "http://www.w3.org/TR/2001/REC-xml-c14n-20010315"));
                /* </CanonicalizationMethod> */

                deepfw::xml::element sign_method("SignatureMethod");

                /* <SignatureMethod> */
                sign_method.set_attribute(deepfw::xml::attribute("Algorithm", "http://www.w3.org/2000/09/xmldsig#rsa-sha1"));
                /* </SignatureMethod> */

                this->reference_element_ = new deepfw::xml::element("Reference");
                {
                    /* <Reference> */
                    deepfw::xml::element transforms_element("Transforms");
                    {
                        /* <Transforms> */
                        deepfw::xml::element transform01("Transform");

                        /* <Transform> */
                        transform01.set_attribute(deepfw::xml::attribute("Algorithm", "http://www.w3.org/2000/09/xmldsig#enveloped-signature"));
                        /* </Transform> */

                        deepfw::xml::element transform02("Transform");

                        /* <Transform> */
                        transform02.set_attribute(deepfw::xml::attribute("Algorithm", "http://www.w3.org/TR/2001/REC-xml-c14n-20010315"));
                        /* </Transform> */

                        transforms_element.append_node(transform01);
                        transforms_element.append_node(transform02);
                        /* </Transforms> */
                    }

                    deepfw::xml::element digest_method_element("DigestMethod");

                    /* <DigestMethod> */
                    digest_method_element.set_attribute(deepfw::xml::attribute("Algorithm", "http://www.w3.org/2000/09/xmldsig#sha1"));
                    /* </DigestMethod> */

                    this->digest_value_element_ = new deepfw::xml::element("DigestValue");

                    this->reference_element_->append_node(transforms_element);
                    this->reference_element_->append_node(digest_method_element);
                    this->reference_element_->append_node(*this->digest_value_element_);
                    /* </Reference> */
                }

                this->signed_info_element_->append_node(c14n_method);
                this->signed_info_element_->append_node(sign_method);
                this->signed_info_element_->append_node(*this->reference_element_);
                /* </SignedInfo> */
            }


            /* <SignatureValue> */
            this->signature_value_element_ = new deepfw::xml::element("SignatureValue");
            /* </SignatureValue> */

            deepfw::xml::element key_info_element("KeyInfo");
            {
                /* <KeyInfo> */
                deepfw::xml::element x509_data_element("X509Data");
                {
                    /* <X509Data> */
                    this->x509_certificate_element_ = new deepfw::xml::element("X509Certificate");

                    x509_data_element.append_node(*this->x509_certificate_element_);
                    /* </X509Data> */
                }

                key_info_element.append_node(x509_data_element);
                /* </KeyInfo> */
            }

            this->signature_element_->append_node(*this->signed_info_element_);
            this->signature_element_->append_node(*this->signature_value_element_);
            this->signature_element_->append_node(key_info_element);
            /* </Signature> */
        }

        /* set namespace */
        deepfw::xml::detail::backend::libxml2::backend_data_helper sign_data(internal_node_data_getter<deepfw::xml::detail::node_storage>::get(*this->signature_element_));

        xmlSetNs(sign_data->node_, xmlNewNs(sign_data->node_, reinterpret_cast<const xmlChar *>("http://www.w3.org/2000/09/xmldsig#"), nullptr));

        if(root_element != nullptr)
            root_element->append_node(*this->signature_element_);
    }

    inline ~deepfw_gambi_signature_tree() {
        delete this->signature_element_;
        delete this->reference_element_;
        delete this->signed_info_element_;
        delete this->digest_value_element_;
        delete this->signature_value_element_;
        delete this->x509_certificate_element_;
    }

    void set_certificate_data(const std::string &x509_as_base64) {
        deepfw::xml::text x509_text(x509_as_base64);
        this->x509_certificate_element_->append_node(x509_text);
    }

    void set_referenced_uri(const std::string &uri) {
        this->reference_element_->set_attribute(deepfw::xml::attribute("URI", uri));
    }

    void set_digest_value(const std::string &value) {
        deepfw::xml::text digest_text(value);
        this->digest_value_element_->append_node(digest_text);
    }

    void set_signature_value(const std::string &value) {
        deepfw::xml::text sign_text(value);
        this->signature_value_element_->append_node(sign_text);
    }

    const deepfw::xml::element &get_signature_element() const {
        return *this->signature_element_;
    }

    const deepfw::xml::element &get_signed_info_element() const {
        return *this->signed_info_element_;
    }

private:
    deepfw::xml::element *signature_element_;
    deepfw::xml::element *reference_element_;
    deepfw::xml::element *signed_info_element_;
    deepfw::xml::element *digest_value_element_;
    deepfw::xml::element *signature_value_element_;
    deepfw::xml::element *x509_certificate_element_;
};

static bool deepfw_gambi_read_pkcs12(const deepfw::core::byte_array &pkcs12_data, const std::string &pkcs12_password, std::string &certificate_as_base64, deepfw_gambi_private_key &raii_private_key)
{
    bool success = false;

    /*
    * Antes da versão 1.0.2g o primeiro parâmetro da função BIO_new_mem_buf era 'void *'
    * e não 'const void *'.
    */
#if OPENSSL_VERSION_NUMBER >= 0x1000207fL
    BIO *bio = BIO_new_mem_buf(pkcs12_data.data(), deepfw::core::adjust_integral<int>(pkcs12_data.size()));
#else
    BIO *bio = BIO_new_mem_buf(const_cast<deepfw::core::byte_array::pointer>(pkcs12_data.data()), deepfw::core::adjust_integral<int>(pkcs12_data.size()));
#endif

    if(bio != nullptr) {
        PKCS12 *p12 = d2i_PKCS12_bio(bio, nullptr);

        if(p12 != nullptr) {
            if(PKCS12_verify_mac(p12, pkcs12_password.c_str(), deepfw::core::adjust_integral<int>(pkcs12_password.length())) == 1) {
                EVP_PKEY *private_key = nullptr;
                X509 *certificate = nullptr;
                STACK_OF(X509) *certificate_chain = nullptr;

                if(PKCS12_parse(p12, pkcs12_password.c_str(), &private_key, &certificate, &certificate_chain) >= 0) {
                    BIO *bio_cert = BIO_new(BIO_s_mem());

                    if(bio_cert != nullptr) {
                        if(i2d_X509_bio(bio_cert, certificate) == 1) {
                            //BIO_flush(bio_cert)
                            if(BIO_ctrl(bio_cert, BIO_CTRL_FLUSH, 0, nullptr) == 1) {
                                unsigned char *cert_data;
                                long cert_data_size = BIO_ctrl(bio_cert, BIO_CTRL_INFO, 0, reinterpret_cast<void *>(&cert_data)); //BIO_get_mem_data(bio_cert, &cert_data);

                                raii_private_key.set_ptr(private_key);

                                success = true;
                                private_key = nullptr;
                                certificate_as_base64 = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, cert_data, cert_data_size);
                            } else {
                                /* FIXME: set error */
                            }
                        } else {
                            /* FIXME: set error */
                        }

                        BIO_free(bio_cert);
                    } else {
                        /* FIXME: set error */
                    }

                    if(private_key != nullptr)
                        EVP_PKEY_free(private_key);

                    X509_free(certificate);
                    //sk_X509_pop_free(certificate_chain, &X509_free);
                    sk_pop_free(reinterpret_cast<_STACK *>(certificate_chain), reinterpret_cast<void (*)(void *)>(&X509_free));
                } else {
                    /* FIXME: set error */
                }
            } else {
                /* FIXME: set error */
            }

            PKCS12_free(p12);
        } else {
            /* FIXME: set error */
        }

        BIO_free(bio);
    } else {
        /* FIXME: set error */
    }

    return success;
}

static bool deepfw_gambi_sign_xml(const std::string &xml, const deepfw::cryptography::evp_private_key &evp_private_key, std::string &signed_data)
{
    deepfw::core::result_status status;
    bool success = false;
    EVP_MD_CTX *ctx = EVP_MD_CTX_create();

    if(ctx != nullptr) {
        if(EVP_SignInit_ex(ctx, EVP_sha1(), nullptr) == 1) {
            if(EVP_SignUpdate(ctx, xml.c_str(), xml.length()) == 1) {
                unsigned int size = 0;
                deepfw::core::byte_array ba;

                EVP_PKEY * evp_pkey = nullptr;
                auto der = deepfw::cryptography::save_evp_private_key(deepfw::cryptography::encoding::der, evp_private_key, status);

                if(!der.has_value()) {
                    status.set_argument("", "");
                    return false;
                }

                const unsigned char * buffer = der->data();
                const unsigned char ** key_buffer = &buffer;

                auto type = evp_private_key.get_type();

                if(!type.has_value()) {
                    status.set_argument("", "");
                    return false;
                }

                d2i_PrivateKey(deepfw::cryptography::detail::openssl::to_type(*type),
                               &evp_pkey, key_buffer, deepfw::core::adjust_integral<long int>(der->size()));

                ba.resize(deepfw::core::adjust_integral<unsigned long>(EVP_PKEY_size(evp_pkey)));

                if(EVP_SignFinal(ctx, ba.data(), &size, evp_pkey) == 1) {
                    ba.resize(size);

                    success = true;
                    signed_data = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, ba);
                } else {
                    /* FIXME: set error */
                }

                EVP_PKEY_free(evp_pkey);
            } else {
                /* FIXME: set error */
            }
        } else {
            /* FIXME: set error */
        }

        EVP_MD_CTX_destroy(ctx);
    } else {
        /* FIXME: set error */
    }

    return success;
}

static bool deepfw_gambi_c14n_is_visible_callback_impl(xmlNodeSet *set, xmlNode *node, xmlNode *parent, bool invert)
{
    int in_set;

    if(node->type != XML_NAMESPACE_DECL) {
        in_set = xmlXPathNodeSetContains(set, node);
    } else {
        xmlNs ns;

        std::memcpy(&ns, node, sizeof(ns));

        /* this is a libxml hack! check xpath.c for details */
        if((parent != nullptr) && (parent->type == XML_ATTRIBUTE_NODE)) {
            ns.next = reinterpret_cast<xmlNs *>(parent->parent);
        } else {
            ns.next = reinterpret_cast<xmlNs *>(parent);
        }

        /*
         * If the input is an XPath node-set, then the node-set must explicitly
         * contain every node to be rendered to the canonical form.
         */
        in_set = xmlXPathNodeSetContains(set, reinterpret_cast<xmlNode *>(&ns));
    }

    if(in_set)
        return !invert;

    if(parent != nullptr && parent->type == XML_ELEMENT_NODE)
        return deepfw_gambi_c14n_is_visible_callback_impl(set, parent, parent->parent, invert);

    return invert;
}

static int deepfw_gambi_c14n_is_visible_callback(void *ptr, xmlNode *node, xmlNode *parent)
{
    const deepfw_gambi_nodeset * const node_set = reinterpret_cast<deepfw_gambi_nodeset *>(ptr);

    if(node->type == XML_COMMENT_NODE)
        return 0;

    if(deepfw_gambi_c14n_is_visible_callback_impl(node_set->include_, node, parent, false)) {
        if(node_set->exclude_ == nullptr || deepfw_gambi_c14n_is_visible_callback_impl(node_set->exclude_, node, parent, true))
            return 1;
    }

    return 0;
}

static int deepfw_gambi_buffer_write_callback(void *ctx, const char *buffer, int length)
{
    int bytes_written = 0;
    std::string *str = reinterpret_cast<std::string *>(ctx);

    while(bytes_written < length) {
        std::string::size_type block_size = deepfw::core::adjust_integral<std::string::size_type>(length - bytes_written);

        if(block_size < 1)
            break;

        str->append(buffer + bytes_written, block_size);

        bytes_written += block_size;
    }

    return bytes_written;
}

static int deepfw_gambi_buffer_close_callback(void *)
{
    return 0;
}

}

void *deepfw::xml::gambi::get_internal_data(deepfw::xml::node &n, int d)
{
    if(d == 1)
        return &n.storage_;
    else if(d == 2)
        return &n.ctx_;

    return nullptr;
}

deepfw::core::optional<
    std::pair<
        deepfw::xml::node_ref<deepfw::xml::element>,
        deepfw::xml::node_ref<deepfw::xml::element>
    >
> get_element_by_path(const std::string &path_tag,
                      deepfw::xml::node_ref<deepfw::xml::element> &parent)
{
    const auto slash_index = path_tag.find("/");
    std::string tag_name = path_tag.substr(0, slash_index);

    for(auto it = parent.get().begin(); it != parent.get().end(); ++it) {
        auto n_ref = (*it);

        if(n_ref.get().type() == deepfw::xml::node_type::element && n_ref.get().name() == tag_name) {
            auto current_element = deepfw::xml::node_ref<deepfw::xml::element>(deepfw::xml::node_cast<deepfw::xml::element &>(n_ref.get()));
            if(slash_index != std::string::npos) {
                return get_element_by_path(path_tag.substr(slash_index+1), current_element);

            } else {
                return std::make_pair(parent, current_element);
            }
        }
    }

    return deepfw::core::nullopt;
}


bool deepfw::xml::gambi::assinar_documento(deepfw::xml::document &doc, const std::string &path_tag, const deepfw::core::byte_array &pkcs12_data, const std::string &pkcs12_password)
{
    std::string certificate_data;
    deepfw_gambi_private_key private_key;

    if(!deepfw_gambi_read_pkcs12(pkcs12_data, pkcs12_password, certificate_data, private_key))
        return false;

    deepfw::core::optional<deepfw::xml::node_ref<deepfw::xml::element>> opt_root_element = doc.get_root_element();

    if(!opt_root_element.has_value()) {
        /* FIXME: set error, documento inválido */
        return false;
    }

    /// first  -> parent
    /// second -> child
    auto element_found = get_element_by_path(path_tag, opt_root_element.value());

    if(!element_found.has_value()) {
        /* FIXME: set error, elemento 'element_name' não encontrado */
        return false;
    }

    deepfw::xml::element &element_to_be_signed = element_found.value().second.get();

    deepfw::core::optional<deepfw::xml::attribute> opt_id_attr = element_to_be_signed.get_attribute("Id");

    if(!opt_id_attr.has_value()) {
        /* FIXME: set error, elemento 'element_name' não possui o atributo "Id" */
        return false;
    }

    deepfw_gambi_signature_tree sign_tree(&element_found.value().first.get());

    sign_tree.set_certificate_data(certificate_data);
    sign_tree.set_referenced_uri("#" + opt_id_attr.value().get_value());

    deepfw::cryptography::cryptographic_hash crypto_hash(deepfw::cryptography::cryptographic_hash::algorithm::sha1);

    crypto_hash.update(deepfw::xml::gambi::canonicalizar_documento(doc, element_to_be_signed, &sign_tree.get_signature_element()));

    sign_tree.set_digest_value(deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, crypto_hash.finish()));

    std::string signed_as_base64;
    const std::string c14n_sign = deepfw::xml::gambi::canonicalizar_documento(doc, sign_tree.get_signed_info_element(), nullptr);

    /*if(!deepfw_gambi_sign_xml(c14n_sign, private_key, signed_as_base64))
        return false;*/

    sign_tree.set_signature_value(signed_as_base64);

    return true;
}

bool deepfw::xml::gambi::assinar_documento(deepfw::xml::document &doc, const std::string &path_tag, const deepfw::cryptography::x509_certificate &certificate, const deepfw::cryptography::evp_private_key &evp_private_key)
{
    deepfw::core::result_status status;
    deepfw::core::optional<deepfw::xml::node_ref<deepfw::xml::element>> opt_root_element = doc.get_root_element();

    if(!opt_root_element.has_value()) {
        /* FIXME: set error, documento inválido */
        return false;
    }

    auto element_found = get_element_by_path(path_tag, opt_root_element.value());

    if(!element_found.has_value()) {
        /* FIXME: set error,  elemento em 'path_tag' nao encontrado */
        return false;
    }

    deepfw::xml::element &element_to_be_signed = element_found.value().second.get();

    deepfw::core::optional<deepfw::xml::attribute> opt_id_attr = element_to_be_signed.get_attribute("Id");

    if(!opt_id_attr.has_value()) {
        /* FIXME: set error, elemento 'element_name' não possui o atributo "Id" */
        return false;
    }

    deepfw_gambi_signature_tree sign_tree(&element_found.value().first.get());

    auto der = deepfw::cryptography::save_x509_certificate(deepfw::cryptography::encoding::pem, certificate, status);

    if(!status.has_succedded() || !der.has_value())
        return false;

    auto pem = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, der.value());

    sign_tree.set_certificate_data(pem); /* certificate::to_pem retorna em base64 */
    sign_tree.set_referenced_uri("#" + opt_id_attr.value().get_value());

    deepfw::cryptography::cryptographic_hash crypto_hash(deepfw::cryptography::cryptographic_hash::algorithm::sha1);

    crypto_hash.update(deepfw::xml::gambi::canonicalizar_documento(doc, element_to_be_signed, &sign_tree.get_signature_element()));

    sign_tree.set_digest_value(deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, crypto_hash.finish()));

    std::string signed_as_base64;
    const std::string c14n_sign = deepfw::xml::gambi::canonicalizar_documento(doc, sign_tree.get_signed_info_element(), nullptr);

    if(!deepfw_gambi_sign_xml(c14n_sign, evp_private_key, signed_as_base64))
        return false;

    sign_tree.set_signature_value(signed_as_base64);

    return true;
}

bool deepfw::xml::gambi::assinar_elemento(deepfw::xml::document &doc, deepfw::xml::element &parent, deepfw::xml::element &element, const deepfw::cryptography::x509_certificate &certificate, const deepfw::cryptography::evp_private_key &evp_private_key)
{
    deepfw::core::result_status status;
    deepfw::core::optional<deepfw::xml::attribute> opt_id_attr = element.get_attribute("Id");

    if(!opt_id_attr.has_value()) {
        /* FIXME: set error, elemento 'element_name' não possui o atributo "Id" */
        return false;
    }

    deepfw::xml::element signature("Signature");

    deepfw_gambi_signature_tree sign_tree(&parent);

    auto der = deepfw::cryptography::save_x509_certificate(deepfw::cryptography::encoding::pem, certificate, status);

    if(!status.has_succedded() || !der.has_value())
        return false;

    auto pem = deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, der.value());

    sign_tree.set_certificate_data(pem); /* certificate::to_pem retorna em base64 */
    sign_tree.set_referenced_uri("#" + opt_id_attr.value().get_value());

    deepfw::cryptography::cryptographic_hash crypto_hash(deepfw::cryptography::cryptographic_hash::algorithm::sha1);

    crypto_hash.update(deepfw::xml::gambi::canonicalizar_documento(doc, element, nullptr));

    sign_tree.set_digest_value(deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding::base64, crypto_hash.finish()));

    std::string signed_as_base64;
    const std::string c14n_sign = deepfw::xml::gambi::canonicalizar_documento(doc, sign_tree.get_signed_info_element(), nullptr);

    if(!deepfw_gambi_sign_xml(c14n_sign, evp_private_key, signed_as_base64))
        return false;

    sign_tree.set_signature_value(signed_as_base64);

    return true;
}

std::string deepfw::xml::gambi::canonicalizar_documento(const deepfw::xml::document &doc, const deepfw::xml::element &include_tree, const deepfw::xml::element *exclude_tree)
{
    deepfw::xml::detail::backend::libxml2::const_backend_data_helper doc_data(internal_node_data_getter<deepfw::xml::detail::node_storage>::get(doc));
    deepfw::xml::detail::backend::libxml2::const_backend_data_helper inctree_data(internal_node_data_getter<deepfw::xml::detail::node_storage>::get(include_tree));

    deepfw_gambi_nodeset node_set;

    node_set.include_ = xmlXPathNodeSetCreate(inctree_data->node_);

    if(exclude_tree != nullptr) {
        deepfw::xml::detail::backend::libxml2::const_backend_data_helper exctree_data(internal_node_data_getter<deepfw::xml::detail::node_storage>::get(*exclude_tree));

        node_set.exclude_ = xmlXPathNodeSetCreate(exctree_data->node_);
    } else {
        node_set.exclude_ = nullptr;
    }

    std::string str;

    xmlOutputBuffer *ob = xmlOutputBufferCreateIO(&deepfw_gambi_buffer_write_callback, &deepfw_gambi_buffer_close_callback, &str, nullptr);

    const int c14n_result = xmlC14NExecute(doc_data->document_, &deepfw_gambi_c14n_is_visible_callback, &node_set, XML_C14N_1_0, nullptr, 0, ob);

    xmlOutputBufferClose(ob);
    xmlXPathFreeNodeSet(node_set.include_);

    if(node_set.exclude_ != nullptr)
        xmlXPathFreeNodeSet(node_set.exclude_);

    if(c14n_result < 0)
        return std::string();

    return str;
}

void deepfw::xml::gambi::set_namespace(deepfw::xml::element& element, const std::string& uri)
{
    deepfw::xml::detail::backend::libxml2::backend_data_helper element_data(internal_node_data_getter<deepfw::xml::detail::node_storage>::get(element));
    xmlSetNs(element_data->node_, xmlNewNs(element_data->node_, reinterpret_cast<const xmlChar *>(uri.data()), nullptr));
}
