#ifndef DEEP_CRYPTOGRAPHY_XML_SIGNER_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_SIGNER_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"
#include "deep/cryptography/pkcs12.hpp"
#include "deep/xml/document.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS signer
{
public:
    struct pimpl_allocator_type;

    signer(const deep::cryptography::x509_certificate &certificate, const deep::cryptography::evp_private_key &key);
    signer(const signer &other);
    signer(signer &&other) noexcept;
    ~signer();

    void set_certificate(const deep::cryptography::x509_certificate &certificate);
    void set_key(const deep::cryptography::evp_private_key &key);

    void execute(deep::xml::document &document, deep::core::result::stack &rs);
    void execute(deep::xml::element &root, deep::core::result::stack &rs);

    signer& operator=(const signer &other);
    signer& operator=(signer &&other) noexcept;

    void swap(signer &other) noexcept;

private:
    deep::core::pimpl::storage<signer> impl_;
};

} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_SIGNER_HPP_INCLUDED */
