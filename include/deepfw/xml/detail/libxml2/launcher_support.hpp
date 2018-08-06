#ifndef DEEP_XML_DETAIL_LIBXML2_LAUNCHERSUPPORT_HPP_INCLUDED
#define DEEP_XML_DETAIL_LIBXML2_LAUNCHERSUPPORT_HPP_INCLUDED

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
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deep */

#endif /* DEEP_XML_DETAIL_LIBXML2_LAUNCHERSUPPORT_HPP_INCLUDED */
