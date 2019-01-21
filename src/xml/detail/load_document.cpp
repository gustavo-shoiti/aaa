#include "deep/xml/detail/load_document.hpp"
#include "deep/xml/detail/libxml2/launcher_support.hpp"
#include "deep/xml/result_category.hpp"
#include "deep/xml/element.hpp"

#include "deep/core/adjust_integral.hpp"
#include "deep/core/string_form.hpp"

#include <vector>

namespace {

class libxml2_error_handler
{
public:
    libxml2_error_handler() {
        xmlGenericErrorFunc local_generic_function = libxml2_error_handler::generic_error_function;
        deep::xml::detail::libxml2::get_functions()->initGenericErrorDefaultFunc(&local_generic_function);
    }

    ~libxml2_error_handler() {
        deep::xml::detail::libxml2::get_functions()->initGenericErrorDefaultFunc(nullptr);
        libxml2_error_handler::rs_.reset();
    }

    libxml2_error_handler(const libxml2_error_handler &) = delete;
    libxml2_error_handler(libxml2_error_handler &&) = delete;

    deep::core::result::stack get_result_stack() {
        return libxml2_error_handler::rs_;
    }

private:
    static void generic_error_function(void *, const char * msg, ...) {
        static unsigned int sequence_value = 1;

        if(!libxml2_error_handler::rs_.has_failed())
            libxml2_error_handler::rs_.assign(deep::xml::load_result_code::read_error_t());

        std::vector<char> buffer(2048, '\0');

        va_list vlist;
        va_start(vlist, msg);
        std::vsnprintf(buffer.data(), buffer.size(), msg, vlist);
        va_end(vlist);

        std::string cpp_str(buffer.begin(), buffer.end());

        std::string str_sequence_value;
        if (deep::core::to_string(str_sequence_value, sequence_value++) != deep::core::formatter_status::success)
            str_sequence_value = "?";

        libxml2_error_handler::rs_.begin()->set_argument("value-"+(str_sequence_value), cpp_str);
    }

    thread_local static deep::core::result::stack rs_;
};

thread_local deep::core::result::stack libxml2_error_handler::rs_;

deep::xml::element &deep_xml_load_element(deep::xml::element &parent, const xmlNode *, deep::core::result::stack &);

std::string deep_xml_to_string(const xmlChar *str)
{
    if(str == nullptr)
        return {};

    std::size_t size = deep::core::adjust_integral<std::size_t>(deep::xml::detail::libxml2::get_functions()->xmlStrlen(str));

    return std::string(reinterpret_cast<const char *>(str), size);
}

deep::xml::text deep_xml_load_text(const xmlNode *node, deep::core::result::stack &rs)
{
    if(node->type != XML_TEXT_NODE) {
        rs.assign(deep::xml::load_result_code::unexpected_node_type_t(), std::to_string(XML_TEXT_NODE), std::to_string(node->type));
        return {};
    }

    return deep::xml::text(deep_xml_to_string(node->content));
}

deep::xml::cdata_section deep_xml_load_cdata_section(const xmlNode *node, deep::core::result::stack &rs)
{
    if(node->type != XML_CDATA_SECTION_NODE) {
        rs.assign(deep::xml::load_result_code::unexpected_node_type_t(), std::to_string(XML_CDATA_SECTION_NODE), std::to_string(node->type));
        return {};
    }

    return deep::xml::cdata_section(deep_xml_to_string(node->content));
}

deep::xml::namespace_id deep_xml_load_namespace(const xmlNs *ns, deep::core::result::stack &rs)
{
    if(ns->type != XML_NAMESPACE_DECL) {
        rs.assign(deep::xml::load_result_code::unexpected_node_type_t(), std::to_string(XML_NAMESPACE_DECL), std::to_string(ns->type));
        return deep::xml::namespace_id("_dummy_name", "_dummy_uri");
    }

    return deep::xml::namespace_id(deep_xml_to_string(ns->prefix), deep_xml_to_string(ns->href));
}

deep::xml::attribute deep_xml_load_attribute(const xmlAttr *attr, deep::core::result::stack &rs)
{
    const deep::xml::attribute error_attr("_dummy_name", "_dummy_value");

    if(attr->type != XML_ATTRIBUTE_NODE) {
        rs.assign(deep::xml::load_result_code::unexpected_node_type_t(), std::to_string(XML_ATTRIBUTE_NODE), std::to_string(attr->type));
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
        deep::xml::namespace_id new_ns = deep_xml_load_namespace(attr->ns, rs);

        if(rs.has_failed())
            return error_attr;

        return deep::xml::attribute(deep_xml_to_string(attr->name), attr_contents, new_ns);
    }

    return deep::xml::attribute(deep_xml_to_string(attr->name), attr_contents);
}

void deep_xml_load_element_namespaces(deep::xml::element &element, const xmlNs *ns, deep::core::result::stack &rs)
{
    while(ns != nullptr) {
        deep::xml::namespace_id new_ns = deep_xml_load_namespace(ns, rs);

        if(rs.has_failed())
            return;

        element.append_namespace(new_ns, rs);

        if(rs.has_failed())
            return;

        ns = ns->next;
    }
}

void deep_xml_load_element_attributes(deep::xml::element &element, const xmlAttr *attr, deep::core::result::stack &rs)
{
    while(attr != nullptr) {
        deep::xml::attribute new_attr = deep_xml_load_attribute(attr, rs);

        if(rs.has_failed())
            return;

        element.append_attribute(new_attr, rs);

        if(rs.has_failed())
            return;

        attr = attr->next;
    }
}

void deep_xml_load_element_children(deep::xml::element &element, const xmlNode *child, deep::core::result::stack &rs)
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
            rs.assign(deep::xml::load_result_code::unknown_node_type_t(), std::to_string(child->type));
            return;
        }

        child = child->next;
    }
}

deep::xml::element &deep_xml_load_element(deep::xml::element &parent, const xmlNode *node, deep::core::result::stack &rs)
{
    deep::xml::element &new_element = *parent.append_node(deep::xml::element(deep_xml_to_string(node->name))); //(deep_xml_to_string(node->name));

    if(node->type != XML_ELEMENT_NODE) {
        rs.assign(deep::xml::load_result_code::unexpected_node_type_t(), std::to_string(XML_ELEMENT_NODE), std::to_string(node->type));
        return new_element;
    }

    deep_xml_load_element_namespaces(new_element, node->nsDef, rs);

    if(rs.has_failed())
        return new_element;

    deep_xml_load_element_attributes(new_element, node->properties, rs);

    if(rs.has_failed())
        return new_element;

    if(node->ns != nullptr) {
        deep::xml::namespace_id new_ns = deep_xml_load_namespace(node->ns, rs);

        if(rs.has_failed())
            return new_element;

        new_element.set_associated_namespace(new_ns, rs);

        if(rs.has_failed())
            return new_element;
    }

    deep_xml_load_element_children(new_element, node->children, rs);

    return new_element;
}

void deep_xml_load_document_children(deep::xml::document &doc, const xmlNode *child, deep::core::result::stack &rs)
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

deep::xml::document deep_xml_load_document(const xmlDoc *doc, deep::core::result::stack &rs)
{
    deep::xml::document loaded_doc;

    deep_xml_load_document_children(loaded_doc, doc->children, rs);

    if(rs.has_failed())
        return {};

    return loaded_doc;
}

}

deep::xml::document deep::xml::detail::load_document(const deep::core::byte_array &bytes, deep::core::result::stack &rs)
{
    libxml2_error_handler error_handler;

    xmlDoc *xml_doc = deep::xml::detail::libxml2::get_functions()->xmlReadMemory(reinterpret_cast<const char *>(bytes.data()),
                                                                                 deep::core::adjust_integral<int>(bytes.size()),
                                                                                 nullptr, /* URL */
                                                                                 nullptr, /* encoding */
                                                                                 0); /* options */

    deep::xml::detail::libxml2::get_functions()->initGenericErrorDefaultFunc(nullptr);

    rs = error_handler.get_result_stack();

    if(rs.has_failed())
        return {};

    if(xml_doc == nullptr) {
        rs.assign(deep::xml::load_result_code::read_error_t());
        return {};
    }

    deep::xml::document doc = deep_xml_load_document(xml_doc, rs);

    deep::xml::detail::libxml2::get_functions()->xmlFreeDoc(xml_doc);

    return doc;
}
