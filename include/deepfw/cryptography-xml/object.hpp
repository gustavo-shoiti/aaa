#ifndef __DEEP_CRYPTOGRAPHY_XML_OBJECT_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_OBJECT_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"
#include "deepfw/xml/element.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC object
{
public:
    /* TODO: Para os propósitos até a data de construção desta classe, a mesma não era necessária,
     * sendo construido apenas uma parte com uma lista de atributos. Caso algum dia venha a ser
     * utilizado o element 'object' na assinatura, esta classe deve ser expandida de forma a
     * ser compatível com a documentação: https://www.w3.org/TR/xmldsig-core1/#sec-Object
     */

    object();
    object(const object &other);
    object(object &&other);
    ~object();

    void set_id(const std::string &id);
    std::string get_id() const;

    void set_mime_type(const std::string &string);
    std::string get_mime_type() const;

    void set_encoding(const std::string &encoding);
    std::string get_encoding() const;

    deep::xml::element get_element_template(deepfw::core::result_status &rs) const;

    object& operator=(const object &other);
    object& operator=(object &&other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_OBJECT_HPP_INCLUDED */
