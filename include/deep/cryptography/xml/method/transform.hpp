#ifndef DEEP_CRYPTOGRAPHY_XML_METHOD_TRANSFORM_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_METHOD_TRANSFORM_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"

#include "deep/core/byte_array.hpp"
#include "deep/cryptography/xml/method/canonicalization.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS transform
{
public:
    struct pimpl_allocator_type;

    transform(const transform &other);
    transform(transform &&other) noexcept;
    ~transform();

    std::string get_identifier() const;

    static transform from_identifier(const std::string &identifier, deep::core::result::stack &rs);
    static transform from_canonicalization_method(const deep::cryptography::xml::method::canonicalization &method);
    static transform from_base64();
    static transform from_enveloped_signature();

    deep::core::byte_array execute(const deep::core::byte_array &input, deep::core::result::stack &rs) const;

    transform& operator=(const transform &other);
    transform& operator=(transform &&other) noexcept;

    void swap(transform &other) noexcept;

private:
    transform();
    deep::core::pimpl::storage<transform> impl_;
};

} /* method */
} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_METHOD_TRANSFORM_HPP_INCLUDED */
