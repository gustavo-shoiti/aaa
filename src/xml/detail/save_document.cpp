#include "deepfw/xml/detail/save_document.hpp"
#include "deepfw/xml/element.hpp"

namespace {

std::string deep_xml_save_element(const deep::xml::element &);

std::string deep_xml_get_namespace_prefix_for_name(const deep::xml::namespace_id &ns)
{
    if(ns.get_prefix().empty())
        return {};

    return ns.get_prefix() + ":";
}

std::string deep_xml_get_element_name(const deep::xml::element &e)
{
    const deep::xml::namespace_id * const ns = e.get_associated_namespace();

    if(ns != nullptr)
        return deep_xml_get_namespace_prefix_for_name(*ns) + e.get_name();

    return e.get_name();
}

std::string deep_xml_get_attribute_name(const deep::xml::attribute &attr)
{
    const deep::xml::namespace_id * const ns = attr.get_namespace();

    if(ns != nullptr)
        return deep_xml_get_namespace_prefix_for_name(*ns) + attr.get_name();

    return attr.get_name();
}

std::string deep_xml_save_cdata_section(const deep::xml::cdata_section &cdata)
{
    return "<![CDATA[" + cdata.get_contents() + "]]>";
}

std::string deep_xml_save_text(const deep::xml::text &t)
{
    return t.get_contents();
}

std::string deep_xml_save_node(const deep::xml::node &n)
{
    switch(n.get_type()) {
    case deep::xml::node_type::cdata_section:
        return deep_xml_save_cdata_section(*n.as_cdata_section());

    case deep::xml::node_type::element:
        return deep_xml_save_element(*n.as_element());

    case deep::xml::node_type::text:
        return deep_xml_save_text(*n.as_text());
    }

    /* FIXME: Q_UNREACHABLE-like */
    return {};
}

std::string deep_xml_save_element(const deep::xml::element &e)
{
    std::string element_as_string;

    auto ensure_begin_start_element = [&]() -> bool {
        if(element_as_string.empty()) {
            element_as_string += "<" + deep_xml_get_element_name(e);
            return true;
        }

        return false;
    };

    auto ensure_end_start_element = [&]() -> void {
        if(!element_as_string.empty())
            element_as_string += ">";
    };

    for(const deep::xml::namespace_id &ns : e.get_namespace_range()) {
        ensure_begin_start_element();

        element_as_string += " xmlns";

        if(!ns.get_prefix().empty())
            element_as_string += ":" + ns.get_prefix();

        element_as_string += "=\"" + ns.get_uri() + "\"";
    }

    for(const deep::xml::attribute &attr : e.get_attribute_range()) {
        ensure_begin_start_element();

        element_as_string += " " + deep_xml_get_attribute_name(attr) + "=\"" + attr.get_value() + "\"";
    }

    ensure_end_start_element();

    for(const deep::xml::node &n : e.get_node_range()) {
        if(ensure_begin_start_element())
            ensure_end_start_element();

        element_as_string += deep_xml_save_node(n);
    }

    if(ensure_begin_start_element())
        element_as_string += " />";
    else
        element_as_string += "</" + deep_xml_get_element_name(e) + ">";

    return element_as_string;
}

}

deepfw::core::byte_array deep::xml::detail::save_document(const deep::xml::document &doc, deepfw::core::result_status &)
{
    std::string doc_as_string = "<?xml version=\"1.0\" encoding=\"" + doc.get_enconding() + "\"?>";

    const deep::xml::element * const root = doc.get_root_element();

    if(root != nullptr)
        doc_as_string += deep_xml_save_element(*root);

    return deepfw::core::byte_array(doc_as_string.begin(), doc_as_string.end());
}
