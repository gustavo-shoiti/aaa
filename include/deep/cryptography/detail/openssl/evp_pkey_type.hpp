#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVPPKEYTYPE_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVPPKEYTYPE_HPP_INCLUDED

#include "deep/cryptography/config.hpp"
#include "deep/cryptography/evp_private_key.hpp"

#include "deep/core/optional.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::cryptography::evp_private_key::type to_type(int type) noexcept;
DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN int to_type(deep::cryptography::evp_private_key::type type) noexcept;

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_EVPPKEYTYPE_HPP_INCLUDED */
