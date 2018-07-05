#ifndef __DEEP_CRYPTOGRAPHY_XML_KEY_INFO_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_KEY_INFO_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"

#include "deepfw/xml/element.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC key_info
{
public:
    /* TODO */

    key_info();
    key_info(const key_info &other);
    key_info(key_info &&other);
    ~key_info();

    void add_X509();

    deep::xml::element get_element_template(deepfw::core::result_status &rs) const;

    key_info& operator=(const key_info &other);
    key_info& operator=(key_info &&other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_KEY_INFO_HPP_INCLUDED */
