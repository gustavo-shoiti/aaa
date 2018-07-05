#ifndef __DEEP_XML_DETAIL_LIBXML2_LAUNCHER_SUPPORT_HPP_INCLUDED
#define __DEEP_XML_DETAIL_LIBXML2_LAUNCHER_SUPPORT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deep/launcher/libxml2/functions.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace libxml2 {

DEEP_XMLLIBRARY_PRIVATE const deep::launcher::libxml2::functions *get_functions() noexcept;

} /* libxml2 */
} /* detail */
} /* cryptography */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEP_XML_DETAIL_LIBXML2_LAUNCHER_SUPPORT_HPP_INCLUDED */
