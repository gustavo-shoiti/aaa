#ifndef DEEP_CRYPTOGRAPHY_XML_KEYINFO_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_KEYINFO_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"

#include "deep/xml/element.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS key_info
{
public:
    /* TODO: Para os propósitos até a data de construção desta classe, era necessário apenas o filho
     * correspondente ao 'X509Data', mas existem outros 'elements' documentados para 'KeyInfo',
     * assim, foi implementado apenas para o x509.
     * Para ver outros tipos, veja: https://www.w3.org/TR/xmldsig-core1/#sec-KeyInfo
     */

    struct pimpl_allocator_type;

    key_info();
    key_info(const key_info &other);
    key_info(key_info &&other) noexcept;
    ~key_info();

    void add_X509();

    deep::xml::element get_element_template(deep::core::result::stack &rs) const;

    key_info& operator=(const key_info &other);
    key_info& operator=(key_info &&other) noexcept;

    void swap(key_info &other) noexcept;

private:
    deep::core::pimpl::storage<key_info> impl_;
};

} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_KEYINFO_HPP_INCLUDED */
