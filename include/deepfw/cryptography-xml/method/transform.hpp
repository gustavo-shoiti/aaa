#ifndef __DEEP_CRYPTOGRAPHY_XML_METHOD_TRANSFORM_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_METHOD_TRANSFORM_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/cryptography-xml/method/canonicalization.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC transform
{
public:
    transform(const transform &other);
    transform(transform &&other);
    ~transform();

    std::string get_identifier() const;

    static transform from_identifier(const std::string &identifier, deepfw::core::result_status &rs);
    static transform from_canonicalization_method(const deep::cryptography::xml::method::canonicalization &method);
    static transform from_base64();
    static transform from_enveloped_signature();

    deepfw::core::byte_array execute(const deepfw::core::byte_array &input, deepfw::core::result_status &rs) const;

    transform& operator=(const transform &other);
    transform& operator=(transform &&other);

private:
    struct data;
    transform();
    deepfw::core::pimpl::container<data> impl_;
};

} /* method */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_METHOD_TRANSFORM_HPP_INCLUDED */
