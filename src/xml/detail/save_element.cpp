#include "deep/xml/detail/save_element.hpp"

#include "deep/core/show_message_and_exit.hpp"
#include "deep/core/adjust_integral.hpp"

#include <map>

/* FIXME: implementar a detecção da stdlib utilizada nos headers da lib core */
#if defined(__GLIBCPP__) || defined(__GLIBCXX__)
#if defined(_GLIBCXX_USE_CXX11_ABI)
#if !_GLIBCXX_USE_CXX11_ABI
#define DEEP_GLIBCXX_WITHOUT_CXX11_ABI
#endif
#endif
#endif
/* */

namespace {

static const std::map<char, std::string> xml_escape =
{
    {'\'', "&apos;"},
    {'\"', "&quot;"},
    {'&', "&amp;"},
    {'<', "&lt;"},
    {'>', "&gt;"}
};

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
#if defined(DEEP_GLIBCXX_WITHOUT_CXX11_ABI)
    std::string tmp;

    for(auto c : t.get_contents()) {
        auto escape_it = xml_escape.find(c);

        if(escape_it != xml_escape.end())
            tmp += escape_it->second;
        else
            tmp += c;
    }

    return tmp;
#else
    std::string tmp = t.get_contents();

    /* FIXME: melhorar este codigo */
    for(auto it = tmp.begin(); it != tmp.end(); ++it) {
        auto escape_it = xml_escape.find(*it);
        if(escape_it != xml_escape.end()) {
            it = tmp.insert(tmp.erase(it), escape_it->second.begin(), escape_it->second.end());
            std::advance(it, escape_it->second.length() - 1);
        }
    }

    return tmp;
#endif
}

std::string deep_xml_save_node(const deep::xml::node &n)
{
    switch(n.get_type()) {
    case deep::xml::node_type::cdata_section:
        return deep_xml_save_cdata_section(*n.as_cdata_section());

    case deep::xml::node_type::element:
        return deep::xml::detail::deep_xml_save_element(*n.as_element());

    case deep::xml::node_type::text:
        return deep_xml_save_text(*n.as_text());
    }

    deep::core::show_message_and_exit("Valor nao identificado para o enum 'deep::xml::node_type'", 1);
}

}

std::string deep::xml::detail::deep_xml_save_element(const deep::xml::element &e)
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
