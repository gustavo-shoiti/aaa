#ifndef DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED

#include "deep/cryptography/config.hpp"
#include "deep/core/result_status.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace openssl {

enum class errors {
    generic
};

} /* openssl */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */

namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <> struct result_status_can_be_constructed<deep::cryptography::detail::openssl::errors> { static constexpr bool value = true; };
template <> struct result_category_for_enum<deep::cryptography::detail::openssl::errors> { static const deep::core::result_category &get(const deep::cryptography::detail::openssl::errors &) noexcept; };

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_DETAIL_OPENSSL_ERRORS_HPP_INCLUDED */
