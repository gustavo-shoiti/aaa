#ifndef __DEEP_CRYPTOGRAPHY_XML_SIGNER_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_SIGNER_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"
#include "deepfw/cryptography/pkcs12.hpp"
#include "deepfw/xml/document.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC signer
{
public:
    signer(const deepfw::cryptography::x509_certificate &certificate, const deepfw::cryptography::evp_private_key &key);
    signer(const signer &other);
    signer(signer &&other);
    ~signer();

    void set_certificate(const deepfw::cryptography::x509_certificate &certificate);
    void set_key(const deepfw::cryptography::evp_private_key &key);

    void execute(deep::xml::document &document, deepfw::core::result_status &rs);
    void execute(deep::xml::element &root, deepfw::core::result_status &rs);

    signer& operator=(const signer &other);
    signer& operator=(signer &&other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_SIGNER_HPP_INCLUDED */
