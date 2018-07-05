#ifndef __DEEP_CRYPTOGRAPHY_XML_SIGNATURE_TEMPLATE_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_SIGNATURE_TEMPLATE_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"

#include "deepfw/cryptography-xml/signed_info.hpp"
#include "deepfw/cryptography-xml/key_info.hpp"
#include "deepfw/cryptography-xml/object.hpp"

#include "deepfw/core/optional.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC signature_template
{
public:
    /* Para construir um objeto 'signature_template' é necessário somente um 'signed_info' */
    signature_template(const deep::cryptography::xml::signed_info &signed_info,
                       const deepfw::core::optional<deep::cryptography::xml::key_info> &key_info = {},
                       const std::vector<deep::cryptography::xml::object> &objects = {});

    signature_template(const signature_template &other);
    signature_template(signature_template &&other);
    ~signature_template();

    void set_signed_info(const deep::cryptography::xml::signed_info &signed_info);
    deep::cryptography::xml::signed_info get_signed_info() const;

    void set_key_info(const deepfw::core::optional<deep::cryptography::xml::key_info> &key_info);
    deepfw::core::optional<deep::cryptography::xml::key_info> get_key_info() const;

    //void append_object();

    deep::xml::element get_element_template(deepfw::core::result_status &rs) const;

    signature_template& operator=(const signature_template &other);
    signature_template& operator=(signature_template &&other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_SIGNATURE_TEMPLATE_HPP_INCLUDED */
