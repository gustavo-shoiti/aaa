#include "deepfw/xml/detail/load_document.hpp"
#include "deepfw/xml/detail/libxml2/launcher_support.hpp"
#include "deepfw/xml/status_code.hpp"
#include "deepfw/xml/element.hpp"

#include "deepfw/core/adjust_integral.hpp"

/*
* CUIDADO!!!!1! Se esta macro for utilizada de maneira errada ela se torna um gerador de
*               dangling reference!!!!!
*
* Isso foi necessário porque (antes das novas regras relacionadas a 'copy elision' do C++17)
* o compilador "escolhe" o 'move constructor' mesmo quando ele é 'deleted', e, com essa macro,
* ele passa a "escolher" o 'copy constructor'.
*/
#if __cplusplus < 201703L
namespace {

template <typename T>
inline constexpr const T &deep_xml_fix_move_overload_selection(const T &v) noexcept {
    return v;
}

}

#define DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(_m_Arg) deep_xml_fix_move_overload_selection<std::decay_t<decltype(_m_Arg)>>(_m_Arg)
#else
#define DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(_m_Arg) _m_Arg
#endif

namespace {

deep::xml::element &deep_xml_load_element(deep::xml::element &parent, const xmlNode *, deepfw::core::result_status &);

std::string deep_xml_to_string(const xmlChar *str)
{
    if(str == nullptr)
        return {};

    std::size_t size = deepfw::core::adjust_integral<std::size_t>(deep::xml::detail::libxml2::get_functions()->xmlStrlen(str));

    return std::string(reinterpret_cast<const char *>(str), size);
}

deep::xml::text deep_xml_load_text(const xmlNode *node, deepfw::core::result_status &rs)
{
    if(node->type != XML_TEXT_NODE) {
        rs = deep::xml::load_status_code::unexpected_node_type;
        rs.set_argument("expected_type", std::to_string(XML_TEXT_NODE));
        rs.set_argument("type_found", std::to_string(node->type));
        return {};
    }

    return deep::xml::text(deep_xml_to_string(node->content));
}

deep::xml::cdata_section deep_xml_load_cdata_section(const xmlNode *node, deepfw::core::result_status &rs)
{
    if(node->type != XML_CDATA_SECTION_NODE) {
        rs = deep::xml::load_status_code::unexpected_node_type;
        rs.set_argument("expected_type", std::to_string(XML_TEXT_NODE));
        rs.set_argument("type_found", std::to_string(node->type));
        return {};
    }

    return deep::xml::cdata_section(deep_xml_to_string(node->content));
}

deep::xml::namespace_id deep_xml_load_namespace(const xmlNs *ns, deepfw::core::result_status &rs)
{
    deep::xml::namespace_id new_ns("_dummy_name", "_dummy_uri");

    if(ns->type != XML_NAMESPACE_DECL) {
        rs = deep::xml::load_status_code::unexpected_node_type;
        rs.set_argument("expected_type", std::to_string(XML_NAMESPACE_DECL));
        rs.set_argument("type_found", std::to_string(ns->type));
        return DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(deep::xml::namespace_id("_dummy_name", "_dummy_uri"));
    }

    return DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(deep::xml::namespace_id(deep_xml_to_string(ns->prefix), deep_xml_to_string(ns->href)));
}

deep::xml::attribute deep_xml_load_attribute(const xmlAttr *attr, deepfw::core::result_status &rs)
{
    const deep::xml::attribute error_attr("_dummy_name", "_dummy_value");

    if(attr->type != XML_ATTRIBUTE_NODE) {
        rs = deep::xml::load_status_code::unexpected_node_type;
        rs.set_argument("expected_type", std::to_string(XML_ATTRIBUTE_NODE));
        rs.set_argument("type_found", std::to_string(attr->type));

        return error_attr;
    }

    /* TODO: É necessário verificar o attr->atype??? */

    std::string attr_contents;
    const xmlNode *attr_child = attr->children;

    while(attr_child != nullptr) {
        const deep::xml::text t = deep_xml_load_text(attr_child, rs);

        if(rs.has_failed())
            return error_attr;

        attr_contents += t.get_contents();

        attr_child = attr_child->next;
    }

    if(attr->ns != nullptr) {
        deep::xml::namespace_id new_ns = DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(deep_xml_load_namespace(attr->ns, rs));

        if(rs.has_failed())
            return error_attr;

        return DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(deep::xml::attribute(deep_xml_to_string(attr->name), attr_contents, new_ns));
    }

    return DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(deep::xml::attribute(deep_xml_to_string(attr->name), attr_contents));
}

void deep_xml_load_element_namespaces(deep::xml::element &element, const xmlNs *ns, deepfw::core::result_status &rs)
{
    while(ns != nullptr) {
        deep::xml::namespace_id new_ns = DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(deep_xml_load_namespace(ns, rs));

        if(rs.has_failed())
            return;

        element.append_namespace(new_ns, rs);

        if(rs.has_failed())
            return;

        ns = ns->next;
    }
}

void deep_xml_load_element_attributes(deep::xml::element &element, const xmlAttr *attr, deepfw::core::result_status &rs)
{
    while(attr != nullptr) {
        deep::xml::attribute new_attr = DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(deep_xml_load_attribute(attr, rs));

        if(rs.has_failed())
            return;

        element.append_attribute(new_attr, rs);

        if(rs.has_failed())
            return;

        attr = attr->next;
    }
}

void deep_xml_load_element_children(deep::xml::element &element, const xmlNode *child, deepfw::core::result_status &rs)
{
    while(child != nullptr) {
        switch(child->type) {
        case XML_ELEMENT_NODE: {
            deep_xml_load_element(element, child, rs);

            if(rs.has_failed())
                return;

            break;
        }

        case XML_TEXT_NODE: {
            deep::xml::text t = deep_xml_load_text(child, rs);

            if(rs.has_failed())
                return;

            element.append_node(std::move(t));
            break;
        }

        case XML_CDATA_SECTION_NODE: {
            deep::xml::cdata_section cdata = deep_xml_load_cdata_section(child, rs);

            if(rs.has_failed())
                return;

            element.append_node(std::move(cdata));
            break;
        }

        default:
            rs = deep::xml::load_status_code::unknown_node_type;
            rs.set_argument("node_type", std::to_string(child->type));
            return;
        }

        child = child->next;
    }
}

deep::xml::element &deep_xml_load_element(deep::xml::element &parent, const xmlNode *node, deepfw::core::result_status &rs)
{
    deep::xml::element &new_element = *parent.append_node(deep::xml::element(deep_xml_to_string(node->name))); //(deep_xml_to_string(node->name));

    if(node->type != XML_ELEMENT_NODE) {
        rs = deep::xml::load_status_code::unexpected_node_type;
        rs.set_argument("expected_type", std::to_string(XML_ELEMENT_NODE));
        rs.set_argument("type_found", std::to_string(node->type));
        return new_element;
    }

    deep_xml_load_element_namespaces(new_element, node->nsDef, rs);

    if(rs.has_failed())
        return new_element;

    deep_xml_load_element_attributes(new_element, node->properties, rs);

    if(rs.has_failed())
        return new_element;

    if(node->ns != nullptr) {
        deep::xml::namespace_id new_ns = DEEP_XML_FIX_DELETED_MOVE_OVERLOAD_SELECTION(deep_xml_load_namespace(node->ns, rs));

        if(rs.has_failed())
            return new_element;

        new_element.set_associated_namespace(new_ns, rs);

        if(rs.has_failed())
            return new_element;
    }

    deep_xml_load_element_children(new_element, node->children, rs);

    return new_element;
}

void deep_xml_load_document_children(deep::xml::document &doc, const xmlNode *child, deepfw::core::result_status &rs)
{
    deep::xml::element dummy("temp");

    while(child != nullptr) {
        deep::xml::element &e = deep_xml_load_element(dummy, child, rs);

        if(rs.has_failed())
            return;

        doc.append_node(e, rs);

        if(rs.has_failed())
            return;

        child = child->next;
    }
}

deep::xml::document deep_xml_load_document(const xmlDoc *doc, deepfw::core::result_status &rs)
{
    deep::xml::document loaded_doc;

    deep_xml_load_document_children(loaded_doc, doc->children, rs);

    if(rs.has_failed())
        return {};

    return loaded_doc;
}

}

deep::xml::document deep::xml::detail::load_document(const deepfw::core::byte_array &bytes, deepfw::core::result_status &rs)
{
    xmlDoc *xml_doc = deep::xml::detail::libxml2::get_functions()->xmlReadMemory(reinterpret_cast<const char *>(bytes.data()),
                                                                                 deepfw::core::adjust_integral<int>(bytes.size()),
                                                                                 nullptr, /* URL */
                                                                                 nullptr, /* encoding */
                                                                                 0); /* options */

    if(xml_doc == nullptr) {
        rs = deep::xml::load_status_code::read_error; /* FIXME: set error from libxml2 */
        return {};
    }

    deep::xml::document doc = deep_xml_load_document(xml_doc, rs);

    deep::xml::detail::libxml2::get_functions()->xmlFreeDoc(xml_doc);

    return doc;
}
