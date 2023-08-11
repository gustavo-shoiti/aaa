#ifndef DEEP_CRYPTOGRAPHY_XML_SIGNEDINFO_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_SIGNEDINFO_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"

#include "deep/cryptography/xml/reference.hpp"
#include "deep/cryptography/xml/method/signature.hpp"
#include "deep/cryptography/xml/method/canonicalization.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS signed_info
{
public:
    struct pimpl_allocator_type;

    signed_info(const deep::cryptography::xml::method::canonicalization &canonicalization_method, const deep::cryptography::xml::method::signature &signature);
    signed_info(const signed_info &other);
    signed_info(signed_info &&other) noexcept;
    ~signed_info();

    void set_canonicalization_method(const deep::cryptography::xml::method::canonicalization &canonicalization_method);
    deep::cryptography::xml::method::canonicalization get_canonicalization_method() const;

    void set_signature_method(const deep::cryptography::xml::method::signature &signature_method);
    deep::cryptography::xml::method::signature get_signature() const;

    void add_reference(const deep::cryptography::xml::reference &reference);

    deep::xml::element get_element_template(deep::core::result::stack &rs) const;

    signed_info& operator=(const signed_info &other);
    signed_info& operator=(signed_info &&other) noexcept;

    void swap(signed_info &other) noexcept;

private:
    deep::core::pimpl::storage<signed_info> impl_;
};

} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_SIGNEDINFO_HPP_INCLUDED */
