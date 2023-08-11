#ifndef DEEP_CRYPTOGRAPHY_XML_OBJECT_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_OBJECT_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"
#include "deep/core/pimpl.hpp"
#include "deep/xml/element.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS object
{
public:
    /* TODO: Para os propósitos até a data de construção desta classe, a mesma não era necessária,
     * sendo construido apenas uma parte com uma lista de atributos. Caso algum dia venha a ser
     * utilizado o element 'object' na assinatura, esta classe deve ser expandida de forma a
     * ser compatível com a documentação: https://www.w3.org/TR/xmldsig-core1/#sec-Object
     */
    struct pimpl_allocator_type;

    object();
    object(const object &other);
    object(object &&other) noexcept;
    ~object();

    void set_id(const std::string &id);
    std::string get_id() const;

    void set_mime_type(const std::string &string);
    std::string get_mime_type() const;

    void set_encoding(const std::string &encoding);
    std::string get_encoding() const;

    deep::xml::element get_element_template(deep::core::result::stack &rs) const;

    object& operator=(const object &other);
    object& operator=(object &&other) noexcept;

    void swap(object &other) noexcept;

private:
    deep::core::pimpl::storage<object> impl_;
};

} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_OBJECT_HPP_INCLUDED */
