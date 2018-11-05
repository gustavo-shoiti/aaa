#ifndef DEEP_XML_DETAIL_LIBXML2_LAUNCHERSUPPORT_HPP_INCLUDED
#define DEEP_XML_DETAIL_LIBXML2_LAUNCHERSUPPORT_HPP_INCLUDED

#include "deep/xml/config.hpp"

#include "deep/launcher/libxml2/functions.hpp"

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace libxml2 {

DEEPBASE_XML_VISIBILITY_HIDDEN const deep::launcher::libxml2::functions *get_functions() noexcept;

} /* libxml2 */
} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DETAIL_LIBXML2_LAUNCHERSUPPORT_HPP_INCLUDED */
