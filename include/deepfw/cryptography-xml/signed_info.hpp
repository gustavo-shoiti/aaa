#ifndef __DEEP_CRYPTOGRAPHY_XML_SIGNED_INFO_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_SIGNED_INFO_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"

#include "deepfw/cryptography-xml/reference.hpp"
#include "deepfw/cryptography-xml/method/signature.hpp"
#include "deepfw/cryptography-xml/method/canonicalization.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC signed_info
{
public:
    signed_info(const deep::cryptography::xml::method::canonicalization &canonicalization_method, const deep::cryptography::xml::method::signature &signature);
    signed_info(const signed_info &other);
    signed_info(signed_info &&other);
    ~signed_info();

    void set_canonicalization_method(const deep::cryptography::xml::method::canonicalization &canonicalization_method);
    deep::cryptography::xml::method::canonicalization get_canonicalization_method() const;

    void set_signature_method(const deep::cryptography::xml::method::signature &signature_method);
    deep::cryptography::xml::method::signature get_signature() const;

    void add_reference(const deep::cryptography::xml::reference &reference);

    deep::xml::element get_element_template(deepfw::core::result_status &rs) const;

    signed_info& operator=(const signed_info &other);
    signed_info& operator=(signed_info &&other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_SIGNED_INFO_HPP_INCLUDED */
