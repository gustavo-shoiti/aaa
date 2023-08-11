#ifndef DEEP_CRYPTOGRAPHY_XML_SIGNATURETEMPLATE_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_SIGNATURETEMPLATE_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"

#include "deep/cryptography/xml/signed_info.hpp"
#include "deep/cryptography/xml/key_info.hpp"
#include "deep/cryptography/xml/object.hpp"

#include "deep/core/optional.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS signature_template
{
public:
    struct pimpl_allocator_type;

    /* Para construir um objeto 'signature_template' é necessário somente um 'signed_info' */
    signature_template(const deep::cryptography::xml::signed_info &signed_info,
                       const deep::core::optional<deep::cryptography::xml::key_info> &key_info = {},
                       const std::vector<deep::cryptography::xml::object> &objects = {});

    signature_template(const signature_template &other);
    signature_template(signature_template &&other) noexcept;
    ~signature_template();

    void set_signed_info(const deep::cryptography::xml::signed_info &signed_info);
    deep::cryptography::xml::signed_info get_signed_info() const;

    void set_key_info(const deep::core::optional<deep::cryptography::xml::key_info> &key_info);
    deep::core::optional<deep::cryptography::xml::key_info> get_key_info() const;

    //void append_object();

    deep::xml::element get_element_template(deep::core::result::stack &rs) const;

    signature_template& operator=(const signature_template &other);
    signature_template& operator=(signature_template &&other) noexcept;

    void swap(signature_template &other) noexcept;

private:
    deep::core::pimpl::storage<signature_template> impl_;
};

} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_SIGNATURETEMPLATE_HPP_INCLUDED */
