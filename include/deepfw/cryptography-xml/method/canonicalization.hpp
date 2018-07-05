#ifndef __DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"
#include "deepfw/xml/canonicalization.hpp"

#include "deepfw/core/result_status.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC canonicalization
{
public:
    explicit canonicalization(const deep::xml::canonicalization_parameters::version_1_0 &method);
    explicit canonicalization(const deep::xml::canonicalization_parameters::version_1_0_exclusive &method);
    explicit canonicalization(const deep::xml::canonicalization_parameters::version_1_1 &method);

    canonicalization(const canonicalization &other);
    canonicalization(canonicalization &&other);
    ~canonicalization();

    static canonicalization from_identifier(const std::string &identifier, deepfw::core::result_status &rs);

    std::string get_identifier() const;
    deepfw::core::byte_array execute(const deepfw::core::byte_array &buffer, deepfw::core::result_status &rs) const;

    canonicalization& operator=(const canonicalization &other);
    canonicalization& operator=(canonicalization &&other);

private:
    struct data;
    canonicalization();
    deepfw::core::pimpl::container<data> impl_;
};

} /* method */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED */
