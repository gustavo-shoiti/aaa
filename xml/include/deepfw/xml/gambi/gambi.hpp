#ifndef __DEEPFW_XML_GAMBI_GAMBI_HPP_INCLUDED
#define __DEEPFW_XML_GAMBI_GAMBI_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/document.hpp"

#include "deepfw/core/byte_array.hpp"

#include "deepfw/cryptography/x509_certificate.hpp"
#include "deepfw/cryptography/evp_private_key.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace gambi {

DEEPFW_XMLLIBRARY_PUBLIC bool assinar_documento(deepfw::xml::document &doc, const std::string &element_name, const deepfw::core::byte_array &pkcs12_data, const std::string &pkcs12_password);
DEEPFW_XMLLIBRARY_PUBLIC bool assinar_documento(deepfw::xml::document &doc, const std::string &element_name, const deepfw::cryptography::x509_certificate &certificate, const deepfw::cryptography::evp_private_key &evp_private_key);
DEEPFW_XMLLIBRARY_PUBLIC std::string canonicalizar_documento(const deepfw::xml::document &doc, const deepfw::xml::element &include_tree, const deepfw::xml::element *exclude_tree);
DEEPFW_XMLLIBRARY_PUBLIC void set_namespace(deepfw::xml::element& element, const std::string& uri);

DEEPFW_XMLLIBRARY_PUBLIC bool assinar_elemento(deepfw::xml::document &doc, deepfw::xml::element &parent, deepfw::xml::element &element, const deepfw::cryptography::x509_certificate &certificate, const deepfw::cryptography::evp_private_key &evp_private_key);

} /* gambi */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_GAMBI_GAMBI_HPP_INCLUDED */
