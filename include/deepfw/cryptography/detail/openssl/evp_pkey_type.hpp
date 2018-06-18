#ifndef __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_CERTIFICATE_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_CERTIFICATE_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"

#include "deepfw/cryptography/evp_private_key.hpp"
#include "deepfw/core/optional.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {
namespace detail {
namespace openssl {

/* FIXME: tem que ser HIDDEN */
deepfw::cryptography::evp_private_key::type to_type(int type) noexcept;
DEEPBASE_CRYPTOGRAPHYLIBRARY_FUNCTION_VISIBILITY int to_type(deepfw::cryptography::evp_private_key::type type) noexcept;

} /* openssl */
} /* detail */
} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */


#endif /* __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_CERTIFICATE_HPP_INCLUDED */
