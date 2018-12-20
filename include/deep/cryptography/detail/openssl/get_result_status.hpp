#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_GETRESULTSTATUS_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_GETRESULTSTATUS_HPP_INCLUDED

#include "deep/cryptography/config.hpp"

#include "deep/core/result/status.hpp"
#include "deep/core/utility.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::core::result::status get_result_status();

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_GETRESULTSTATUS_HPP_INCLUDED */
