#ifndef __DEEPFW_XML_GAMBI_GAMBI_HPP_INCLUDED
#define __DEEPFW_XML_GAMBI_GAMBI_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/document.hpp"

#include <string>

namespace deepfw {
namespace xml {
namespace gambi {

DEEPFW_XMLLIBRARY_PUBLIC std::string canonicalizar_documento(const deepfw::xml::document &doc, const deepfw::xml::element &include_tree, const deepfw::xml::element *exclude_tree);

} /* gambi */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_GAMBI_GAMBI_HPP_INCLUDED */
