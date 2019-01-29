#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_GETRESULTSTATUS_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_GETRESULTSTATUS_HPP_INCLUDED

#include "deep/cryptography/config.hpp"

#include "deep/core/utility.hpp"
#include "deep/core/result/stack.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

DEEPBASE_CRYPTOGRAPHY_VISIBILITY_HIDDEN deep::core::result::stack get_result_stack();

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_GETRESULTSTATUS_HPP_INCLUDED */
