#ifndef __DEEP_CRYPTOGRAPHY_XML_SIGNER_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_SIGNER_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"
#include "deepfw/cryptography/evp_private_key.hpp"
#include "deepfw/cryptography/pkcs12.hpp"
#include "deepfw/xml/element.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC signer
{
    DEEPFW_DECLARE_PIMPL(signer)

public:
    signer(const deepfw::cryptography::pkcs12 &pkcs12);
    signer(const signer &other);
    signer(signer &&other) noexcept;
    ~signer();

    void set_pkcs12(const deepfw::cryptography::pkcs12 &pkcs12);

    void execute(deep::xml::document &document,
                 deepfw::core::result_status &rs);

    signer& operator=(const signer &other);
    signer& operator=(signer &&other) noexcept;
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_SIGNER_HPP_INCLUDED */
