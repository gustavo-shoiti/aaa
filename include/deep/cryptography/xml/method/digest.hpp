#ifndef DEEP_CRYPTOGRAPHY_XML_METHOD_DIGEST_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_METHOD_DIGEST_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"
#include "deep/core/result/stack.hpp"
#include "deep/core/byte_array.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS digest
{
public:
    struct pimpl_allocator_type;

    digest(const digest &other);
    digest(digest &&other) noexcept;
    ~digest();

    std::string get_identifier() const;

    static digest from_identifier(const std::string &identifier, deep::core::result::stack &rs);
    static digest from_sha1();
    static digest from_sha256();
    static digest from_sha224();
    static digest from_sha384();
    static digest from_sha512();

    deep::core::byte_array execute(const deep::core::byte_array &input, deep::core::result::stack &rs) const;

    digest& operator=(const digest &other);
    digest& operator=(digest &&other) noexcept;

    void swap(digest &other) noexcept;

private:
    digest();
    deep::core::pimpl::storage<digest> impl_;
};

} /* method */
} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_METHOD_DIGEST_HPP_INCLUDED */
