#ifndef DEEP_XML_DETAIL_SAVEELEMENT_HPP_INCLUDED
#define DEEP_XML_DETAIL_SAVEELEMENT_HPP_INCLUDED

#include "deep/xml/config.hpp"
#include "deep/xml/element.hpp"

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

/* Esta função deve ser usada unica e exclusivamente pela função 'save_document' abaixo e pelo método
 * deep::xml::element::get_contents(), caso seja necessário seu uso em outro local, deve ser discutido
 * para avaliar a possibilidade de uma outra solução, pois esta função não pode ser usada deliberadamente.
 */
DEEPBASE_XML_VISIBILITY_HIDDEN std::string deep_xml_save_element(const deep::xml::element &e, deep::core::result::stack &rs);

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DETAIL_SAVEELEMENT_HPP_INCLUDED */
