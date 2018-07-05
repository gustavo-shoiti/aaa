#ifndef __DEEP_CRYPTOGRAPHY_XML_METHOD_DIGEST_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_XML_METHOD_DIGEST_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"
#include "deepfw/core/result_status.hpp"
#include "deepfw/core/byte_array.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace method {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC digest
{
public:
    digest(const digest &other);
    digest(digest &&other) noexcept;
    ~digest();

    std::string get_identifier() const;

    static digest from_identifier(const std::string &identifier, deepfw::core::result_status &rs);
    static digest from_sha1();
    static digest from_sha256();
    static digest from_sha224();
    static digest from_sha384();
    static digest from_sha512();

    deepfw::core::byte_array execute(const deepfw::core::byte_array &input, deepfw::core::result_status &rs) const;

    digest& operator=(const digest &other);
    digest& operator=(digest &&other) noexcept;

private:
    struct data;
    digest();
    deepfw::core::pimpl::container<data> impl_;
};

} /* method */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_XML_METHOD_DIGEST_HPP_INCLUDED */
