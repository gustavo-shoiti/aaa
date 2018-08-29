#ifndef __DEEP_XML_DETAIL_SAVE_ELEMENT_HPP_INCLUDED
#define __DEEP_XML_DETAIL_SAVE_ELEMENT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/element.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {

/* Esta função deve ser usada unica e exclusivamente pela função 'save_document' abaixo e pelo método
 * deep::xml::element::get_contents(), caso seja necessário seu uso em outro local, deve ser discutido
 * para avaliar a possibilidade de uma outra solução, pois esta função não pode ser usada deliberadamente.
 */
DEEP_XMLLIBRARY_PRIVATE std::string deep_xml_save_element(const deep::xml::element &e);

} /* detail */
DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_DETAIL_SAVE_ELEMENT_HPP_INCLUDED */
