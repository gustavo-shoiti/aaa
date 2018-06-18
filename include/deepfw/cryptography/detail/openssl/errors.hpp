#ifndef __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED
#define __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED

#include "deepfw/cryptography/detail/config.hpp"
#include "deepfw/core/result_category.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace cryptography {
namespace detail {
namespace openssl {

enum class errors {
    generic
};

DEEPBASE_CRYPTOGRAPHYLIBRARY_FUNCTION_VISIBILITY const deepfw::core::result_category &get_result_enum_category(deepfw::cryptography::detail::openssl::errors e) noexcept;

} /* openssl */
} /* detail */
} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

//DEEPBASE_CRYPTOGRAPHYLIBRARY_FUNCTION_VISIBILITY const deepfw::core::result_category &get_result_enum_category(deepfw::cryptography::detail::openssl::errors e) noexcept;

}
DEEPFW_VERSIONNAMESPACE_END
}

#endif /* __DEEPFW_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED */
