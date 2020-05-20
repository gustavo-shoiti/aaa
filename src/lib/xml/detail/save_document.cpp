#include "deep/xml/detail/save_document.hpp"
#include "deep/xml/detail/save_element.hpp"
#include "deep/xml/element.hpp"

deep::core::byte_array deep::xml::detail::save_document(const deep::xml::document &doc, deep::core::result::stack &rs)
{
    std::string doc_as_string = "<?xml version=\"1.0\" encoding=\"" + doc.get_enconding() + "\"?>";

    const deep::xml::element * const root = doc.get_root_element();

    if(root != nullptr)
        doc_as_string += deep::xml::detail::deep_xml_save_element(*root, rs);

    return deep::core::byte_array(doc_as_string.begin(), doc_as_string.end());
}
