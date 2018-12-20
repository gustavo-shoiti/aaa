#ifndef DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED

#include "deep/cryptography/xml/config.hpp"
#include "deep/xml/canonicalization.hpp"

#include "deep/core/result/status.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS canonicalization
{
public:
    explicit canonicalization(const deep::xml::canonicalization_parameters::version_1_0 &method);
    explicit canonicalization(const deep::xml::canonicalization_parameters::version_1_0_exclusive &method);
    explicit canonicalization(const deep::xml::canonicalization_parameters::version_1_1 &method);

    canonicalization(const canonicalization &other);
    canonicalization(canonicalization &&other);
    ~canonicalization();

    static canonicalization from_identifier(const std::string &identifier, deep::core::result::status &rs);

    std::string get_identifier() const;
    deep::core::byte_array execute(const deep::core::byte_array &buffer, deep::core::result::status &rs) const;

    canonicalization& operator=(const canonicalization &other);
    canonicalization& operator=(canonicalization &&other);

private:
    struct data;
    canonicalization();
    deep::core::pimpl::container<data> impl_;
};

} /* method */
} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED */
