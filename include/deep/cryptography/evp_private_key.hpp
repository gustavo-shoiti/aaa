#ifndef DEEP_CRYPTOGRAPHY_EVPPRIVATEKEY_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_EVPPRIVATEKEY_HPP_INCLUDED

#include "deep/cryptography/config.hpp"
#include "deep/cryptography/encoding.hpp"

#include "deep/core/byte_array.hpp"
#include "deep/core/result/status.hpp"
#include "deep/core/optional.hpp"

#include <string>

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CRYPTOGRAPHY_VISIBILITY_CLASS evp_private_key
{
public:
    enum class type : int {
        rsa,
        dsa,
        dh,
        ec
    };

    ~evp_private_key();
    evp_private_key(evp_private_key &&) noexcept;
    evp_private_key(const evp_private_key &);
    evp_private_key& operator=(evp_private_key &&other) noexcept;
    evp_private_key& operator=(const evp_private_key &other);

    static deep::cryptography::evp_private_key from_byte_array(deep::cryptography::encoding encoding, const deep::core::byte_array &bytes_certificate, deep::cryptography::evp_private_key::type type, deep::core::result::status &rs);
    deep::core::byte_array to_byte_array(deep::cryptography::encoding encoding, deep::core::result::status &rs) const;

    deep::cryptography::evp_private_key::type get_type() const;

private:
    evp_private_key();

    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_EVPPRIVATEKEY_HPP_INCLUDED */
