#ifndef DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"
#include "deep/xml/canonicalization.hpp"

#include "deep/core/result/stack.hpp"
#include "deep/core/variant.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS canonicalization
{
public:
    typedef deep::core::variant<deep::xml::canonicalization_parameters::version_1_0, deep::xml::canonicalization_parameters::version_1_0_exclusive, deep::xml::canonicalization_parameters::version_1_1> parameter_type;

    struct pimpl_allocator_type;

    explicit canonicalization(const parameter_type &method);

    canonicalization(const canonicalization &other);
    canonicalization(canonicalization &&other) noexcept;
    ~canonicalization();

    static canonicalization from_identifier(const std::string &identifier, deep::core::result::stack &rs);

    std::string get_identifier() const;
    deep::core::byte_array execute(const deep::core::byte_array &buffer, deep::core::result::stack &rs) const;

    canonicalization& operator=(const canonicalization &other);
    canonicalization& operator=(canonicalization &&other) noexcept;

    void swap(canonicalization &other) noexcept;

private:
    canonicalization();
    deep::core::pimpl::storage<canonicalization> impl_;
};

} /* method */
} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_METHOD_CANONICALIZATION_HPP_INCLUDED */
