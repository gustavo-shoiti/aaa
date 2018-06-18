#ifndef __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_GET_RESULT_STATUS_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_GET_RESULT_STATUS_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"

#include "deepfw/core/result_status.hpp"
#include "deepfw/core/utility.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {
namespace detail {
namespace openssl {

DEEPBASE_CRYPTOGRAPHYLIBRARY_FUNCTION_VISIBILITY deepfw::core::result_status get_result_status();

} /* openssl */
} /* detail */
} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_GET_RESULT_STATUS_HPP_INCLUDED */
