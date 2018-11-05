#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_LAUNCHERSUPPORT_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_LAUNCHERSUPPORT_HPP_INCLUDED

#include "deep/cryptography/config.hpp"

#include "deep/launcher/openssl/functions.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN const deep::launcher::openssl::functions *get_functions() noexcept;

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_LAUNCHERSUPPORT_HPP_INCLUDED */
