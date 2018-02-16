#ifndef __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_LAUNCHER_SUPPORT_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_LAUNCHER_SUPPORT_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"

#include "deep/launcher/openssl/functions.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {
namespace detail {
namespace openssl {

DEEPBASE_CRYPTOGRAPHYLIBRARY_HIDDEN const deep::launcher::openssl::functions *get_functions() noexcept;

} /* openssl */
} /* detail */
} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_LAUNCHER_SUPPORT_HPP_INCLUDED */
