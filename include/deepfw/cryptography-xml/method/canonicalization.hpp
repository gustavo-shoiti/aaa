#ifndef __DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"
#include "deepfw/xml/canonicalization_method.hpp"

#include "deepfw/core/result_status.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC canonicalization
{
    DEEPFW_DECLARE_PIMPL(canonicalization)

public:
    explicit canonicalization(const deep::xml::canonicalization_method &method);
    canonicalization(const canonicalization &other);
    canonicalization(canonicalization &&other);
    ~canonicalization();

    static canonicalization from_identifier(const std::string &identifier, deepfw::core::result_status &rs);

    std::string get_identifier() const;

    deepfw::core::byte_array execute(const deepfw::core::byte_array &buffer, deepfw::core::result_status &rs) const;

    canonicalization& operator=(const canonicalization &other);
    canonicalization& operator=(canonicalization &&other);

private:
    canonicalization();
};

} /* method */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED */
