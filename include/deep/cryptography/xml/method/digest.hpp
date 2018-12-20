#ifndef DEEP_CRYPTOGRAPHY_XML_METHOD_DIGEST_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_XML_METHOD_DIGEST_HPP_INCLUDED

#include "deep/cryptography/xml/config.hpp"
#include "deep/core/result/status.hpp"
#include "deep/core/byte_array.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS digest
{
public:
    digest(const digest &other);
    digest(digest &&other) noexcept;
    ~digest();

    std::string get_identifier() const;

    static digest from_identifier(const std::string &identifier, deep::core::result::status &rs);
    static digest from_sha1();
    static digest from_sha256();
    static digest from_sha224();
    static digest from_sha384();
    static digest from_sha512();

    deep::core::byte_array execute(const deep::core::byte_array &input, deep::core::result::status &rs) const;

    digest& operator=(const digest &other);
    digest& operator=(digest &&other) noexcept;

private:
    struct data;
    digest();
    deep::core::pimpl::container<data> impl_;
};

} /* method */
} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_XML_METHOD_DIGEST_HPP_INCLUDED */
