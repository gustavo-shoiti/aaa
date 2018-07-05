#include "deepfw/xml/detail/load_xml.hpp"
#include "deepfw/xml/element.hpp"
#include "deepfw/xml/text.hpp"
#include "deepfw/xml/node_cast.hpp"
#include "deepfw/xml/result_status_code/process.hpp"
#include "deepfw/xml/detail/libxml2/launcher_support.hpp"

#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/variant.hpp"
#include "deepfw/core/utility.hpp"

#include <libxml/parser.h>
#include <libxml/xmlerror.h>
#include <algorithm>

typedef deepfw::core::variant<deep::xml::text, deep::xml::cdata_section, deep::xml::element> type_child;

namespace {

deep::xml::node parse_node(xmlNode * xml_node, deepfw::core::result_status &rs);

std::string to_string(const xmlChar * xml_string)
{
    if(xml_string == nullptr)
        return {};

    /* FIXME: [sgdfe#105] */
    const char * str = reinterpret_cast<const char *>(xml_string);
    return std::string{str, std::strlen(str)};
}

std::string get_namespace_prefix(xmlNs * ns)
{
    if(ns == nullptr)
        return {};

    return to_string(ns->prefix);
}

void parse_namespace_list(deep::xml::element &element, xmlNs * xml_namespaces, deepfw::core::result_status &rs)
{
    xmlNs * xml_ns = xml_namespaces;

    while(xml_ns != nullptr) {
        if(xml_ns->type != XML_NAMESPACE_DECL) {
            rs = deep::xml::result_status_code::process::erro_ao_ler_xml;
            rs.set_argument("Tipo esperado", "XML_NAMESPACE_DECL");
            rs.set_argument("Tipo recebido", deepfw::core::integral_to_string(static_cast<unsigned int>(xml_ns->type)));
            return;
        }

        element.insert_namespace(element.end_declared_namespace(), to_string(xml_ns->prefix), to_string(xml_ns->href));
        xml_ns = xml_ns->next;
    }
}

void parse_attribute_list(deep::xml::element &element, xmlAttr * xml_attributes, deepfw::core::result_status &rs)
{
    xmlAttr * xml_attr = xml_attributes;

    while(xml_attr != nullptr) {
        if(xml_attr->type != XML_ATTRIBUTE_NODE) {
            rs = deep::xml::result_status_code::process::erro_ao_ler_xml;
            rs.set_argument("Tipo esperado", "XML_ATTRIBUTE_NODE");
            rs.set_argument("Tipo recebido", deepfw::core::integral_to_string(static_cast<unsigned int>(xml_attr->type)));
            return;
        }

        auto node = parse_node(xml_attr->children, rs);

        if(node.get_type() != deep::xml::node_type::text) {
            rs = deep::xml::result_status_code::process::erro_ao_ler_xml;
            rs.set_argument("Tipo esperado", "deep::xml::text");
            return;
        }

        auto it = element.insert_attribute(element.end_attribute(), to_string(xml_attr->name), deep::xml::node_cast<const deep::xml::text&>(node).get_contents());
        it->set_associated_namespace(get_namespace_prefix(xml_attr->ns));

        xml_attr = xml_attr->next;
    }
}

/**/

type_child get_child_from_node(const deep::xml::node &node)
{
    switch(node.get_type()) {
    case deep::xml::node_type::document:
        return {};

    case deep::xml::node_type::element:
        return deep::xml::element{deep::xml::node_cast<const deep::xml::element&>(node)};

    case deep::xml::node_type::text:
        return deep::xml::node_cast<const deep::xml::text&>(node);

    case deep::xml::node_type::cdata_section:
        return deep::xml::node_cast<const deep::xml::cdata_section&>(node);
    }

    return {};
}

void parse_element(deep::xml::element &element, xmlNode * xml_node, deepfw::core::result_status &rs)
{
    if(xml_node == nullptr) {
        rs = deep::xml::result_status_code::process::erro_ao_ler_xml;
        rs.set_argument("xmlNode inválido", "nullptr");
        return;
    }

    parse_namespace_list(element, xml_node->nsDef, rs);
    parse_attribute_list(element, xml_node->properties, rs);

    if(xml_node->ns != nullptr)
        element.set_associated_namespace(element.find_visible_namespace(to_string(xml_node->ns->prefix)));

    xmlNode * children = xml_node->children;

    while(children != nullptr) {
        if(children->type == XML_ELEMENT_NODE) {
            deep::xml::element& ele = element.create_element_child(to_string(children->name));
            parse_element(ele, children, rs);

            if(rs.has_failed())
                return;

        } else if(children->type == XML_TEXT_NODE) {
            element.create_text_child(to_string(children->content));

        } else if(children->type == XML_CDATA_SECTION_NODE) {
            element.create_cdata_section_child(to_string(children->content));
        }

        children = children->next;
    }   
}

deep::xml::node parse_node(xmlNode * xml_node, deepfw::core::result_status &rs)
{
    if(xml_node->type == XML_ELEMENT_NODE) {

        deep::xml::element ele{to_string(xml_node->name)};
        parse_element(ele, xml_node, rs);
        return ele;

    } else if(xml_node->type == XML_TEXT_NODE) {
        return deep::xml::text{to_string(xml_node->content)};

    } else if(xml_node->type == XML_CDATA_SECTION_NODE) {
        return deep::xml::cdata_section{to_string(xml_node->content)};

    } else {
        rs = deep::xml::result_status_code::process::erro_ao_ler_xml;
        rs.set_argument("Tipo não identificado", deepfw::core::integral_to_string(static_cast<unsigned int>(xml_node->type)));
    }

    return deep::xml::nullnode;
}

deep::xml::document parse_document(xmlDoc * xml_doc, deepfw::core::result_status &rs)
{
    deep::xml::document document;

    xmlNode * children = xml_doc->children;

    while(children != nullptr) {
        deep::xml::node node = parse_node(children, rs);
        if(rs.has_failed())
            return {};

        auto child = get_child_from_node(node);

        child.visit([&document](const auto &value) {
            document.append_node(value);
        });

        children = children->next;
    }

    return document;
}

}

deep::xml::document deep::xml::detail::load_document(const deepfw::core::byte_array &bytes, deepfw::core::result_status &rs)
{
    xmlDoc * xml_doc = deep::xml::detail::libxml2::get_functions()->xmlReadMemory(reinterpret_cast<const char *>(bytes.data()),
                                                                                  deepfw::core::adjust_integral<int>(bytes.size()),
                                                                                  nullptr, /* URL */
                                                                                  nullptr, /* encoding */
                                                                                  0); /* options */

    if(xml_doc == nullptr) {
        /* FIXME: set error from libxml */
        rs = deep::xml::result_status_code::process::erro_ao_ler_xml;
        return {};
    }

    deep::xml::document document = parse_document(xml_doc, rs);

    deep::xml::detail::libxml2::get_functions()->xmlFreeDoc(xml_doc);

    return document;
}
