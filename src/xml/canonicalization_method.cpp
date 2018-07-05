#include "deepfw/xml/canonicalization_method.hpp"
#include "deepfw/xml/result_status_code/process.hpp"
#include "deepfw/xml/detail/save_xml.hpp"
#include "deepfw/xml/detail/libxml2/launcher_support.hpp"

#include "deepfw/core/adjust_integral.hpp"

#include "deep/launcher/libxml2.hpp"

#include <libxml/xmlversion.h>
#include <libxml/c14n.h>
#include <libxml/xpathInternals.h>

#include <set>

namespace {

struct DEEP_XMLLIBRARY_PRIVATE canonicalization_method_data
{
    deep::xml::canonicalization_method::mode form_;
    std::vector<deep::xml::canonicalization_parameter> parameters_;
};

int libxml_write_callback(void * ctx, const char * buffer, int length) {
    int bytes_written = 0;
    deepfw::core::byte_array * bytes = reinterpret_cast<deepfw::core::byte_array *>(ctx);

    while(bytes_written < length) {
        deepfw::core::byte_array::size_type block_size = deepfw::core::adjust_integral<deepfw::core::byte_array::size_type>(length - bytes_written);
        if(block_size < 1)
            break;

        deepfw::core::byte_array block = {buffer + bytes_written, buffer + block_size};
        bytes->insert(bytes->end(), block.begin(), block.end());

        bytes_written += block_size;
    }

    return bytes_written;
}

int libxml_close_callback(void *){
    return 0;
}

bool libxml_is_visible_impl(xmlNodeSet *set, xmlNode *node, xmlNode *parent, bool invert)
{
    int in_set;

    if(node->type != XML_NAMESPACE_DECL) {
        in_set = deep::xml::detail::libxml2::get_functions()->xmlXPathNodeSetContains(set, node);
    } else {
        xmlNs ns;

        std::memcpy(&ns, node, sizeof(ns));

        /* this is a libxml hack! check xpath.c for details */
        if((parent != nullptr) && (parent->type == XML_ATTRIBUTE_NODE)) {
            ns.next = reinterpret_cast<xmlNs *>(parent->parent);
        } else {
            ns.next = reinterpret_cast<xmlNs *>(parent);
        }

        /*
         * If the input is an XPath node-set, then the node-set must explicitly
         * contain every node to be rendered to the canonical form.
         */
        in_set = deep::xml::detail::libxml2::get_functions()->xmlXPathNodeSetContains(set, reinterpret_cast<xmlNode *>(&ns));
    }

    if(in_set)
        return !invert;

    if(parent != nullptr && parent->type == XML_ELEMENT_NODE)
        return libxml_is_visible_impl(set, parent, parent->parent, invert);

    return invert;
}

int libxml_is_visible(void * user_data, xmlNodePtr node, xmlNodePtr parent) {
    xmlNodeSetPtr node_set = reinterpret_cast<xmlNodeSetPtr>(user_data);

    if(libxml_is_visible_impl(node_set, node, parent, false)) {
        if(libxml_is_visible_impl(nullptr, node, parent, true))
            return 1;
    }

    return 0;
}

deepfw::core::byte_array canonicalize_xml_buffer(const deepfw::core::byte_array &buffer,
                                                 const std::vector<deep::xml::canonicalization_parameter> &parameters,
                                                 xmlC14NMode mode,
                                                 deepfw::core::result_status &rs)
{
    /* Definição dos possíveis parâmetros para a canonicalização */
    bool with_comments = false;

    for(auto &parameter : parameters) {
        switch(parameter.get_type()) {
        case deep::xml::canonicalization_parameter::type::with_comments:
            with_comments = true;
        }
    }

    xmlDoc * xml_doc = deep::xml::detail::libxml2::get_functions()->xmlReadMemory(reinterpret_cast<const char *>(buffer.data()),
                                                                                  deepfw::core::adjust_integral<int>(buffer.size()),
                                                                                  nullptr, /* URL */
                                                                                  nullptr, /* encoding */
                                                                                  0); /* options */

    if(xml_doc == nullptr) {
        rs = deep::xml::result_status_code::process::erro_ao_canonicalizar;
        rs.set_argument("xmlReadMemory", "Não foi possível obter a esqtrutura da libxml");
        return {};
    }

    deepfw::core::byte_array bytes;
    xmlOutputBuffer *ob = deep::xml::detail::libxml2::get_functions()->xmlOutputBufferCreateIO(libxml_write_callback, libxml_close_callback, &bytes, nullptr);

    if(ob == nullptr) {
        rs = deep::xml::result_status_code::process::erro_ao_canonicalizar;
        rs.set_argument("xmlOutputBufferCreateIO", "Não foi possível criar uma saída progressiva para a canonicalização");
        return {};
    }

    xmlNodeSetPtr node_set = deep::xml::detail::libxml2::get_functions()->xmlXPathNodeSetCreate(deep::xml::detail::libxml2::get_functions()->xmlDocGetRootElement(xml_doc));

    if(node_set == nullptr) {
        rs = deep::xml::result_status_code::process::erro_ao_canonicalizar;
        rs.set_argument("xmlXPathNodeSetCreate", "");
        return {};
    }

    deep::xml::detail::libxml2::get_functions()->xmlC14NExecute(xml_doc,
                                                                libxml_is_visible,
                                                                node_set,
                                                                mode,
                                                                nullptr,
                                                                with_comments,
                                                                ob);


    deep::xml::detail::libxml2::get_functions()->xmlOutputBufferClose(ob);
    deep::xml::detail::libxml2::get_functions()->xmlXPathFreeNodeSet(node_set);
    deep::xml::detail::libxml2::get_functions()->xmlFreeDoc(xml_doc);

    return bytes;
}

xmlC14NMode canonicalization_mode_to_xml_c14n_mode(deep::xml::canonicalization_method::mode form)
{
    switch(form) {
    case deep::xml::canonicalization_method::mode::c14n:
        return XML_C14N_1_0;

    case deep::xml::canonicalization_method::mode::exc_c14n:
        return XML_C14N_EXCLUSIVE_1_0;

    case deep::xml::canonicalization_method::mode::c14n11:
        return XML_C14N_1_1;
    }

    return {};
}

template <typename T>
typename std::enable_if<std::is_same<typename std::decay<T>::type, deep::xml::element>::value ||
                        std::is_same<typename std::decay<T>::type, deep::xml::document>::value,
                        deepfw::core::byte_array>::type
canonicalize_node(const T &node,
                  const std::vector<deep::xml::canonicalization_parameter> &parameters,
                  deep::xml::canonicalization_method::mode mode,
                  deepfw::core::result_status &rs)
{
    deepfw::core::byte_array buffer = T::save(node, rs);
    if(rs.has_failed())
        return {};

    return canonicalize_xml_buffer(buffer, parameters, canonicalization_mode_to_xml_c14n_mode(mode), rs);
}

}

DEEPFW_DEFINE_PIMPL(deep::xml::canonicalization_method, canonicalization_method_data)

deep::xml::canonicalization_method::canonicalization_method(deep::xml::canonicalization_method::mode form, const canonicalization_parameter_list &parameters)
{
    deepfw::core::pimpl::construct_data(this, form, parameters);
}

deep::xml::canonicalization_method::canonicalization_method(const canonicalization_method &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::xml::canonicalization_method::canonicalization_method(canonicalization_method &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::xml::canonicalization_method::~canonicalization_method()
{
    deepfw::core::pimpl::destruct_data(this);
}

deep::xml::canonicalization_method::mode deep::xml::canonicalization_method::get_mode() const
{
    DEEPFW_D(this);
    return d.form_;
}

void deep::xml::canonicalization_method::add_parameter(const canonicalization_parameter &parameter)
{
    DEEPFW_D(this);
    d.parameters_.insert(d.parameters_.end(), parameter);
}

deep::xml::canonicalization_parameter_list deep::xml::canonicalization_method::get_parameter_list() const
{
    DEEPFW_D(this);
    return d.parameters_;
}

deepfw::core::byte_array deep::xml::canonicalization_method::execute(const deepfw::core::byte_array &buffer,
                                                                     deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);
    return canonicalize_xml_buffer(buffer, d.parameters_, canonicalization_mode_to_xml_c14n_mode(d.form_), rs);
}

deepfw::core::byte_array deep::xml::canonicalization_method::execute(const deep::xml::element element,
                                                                     deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);
    return canonicalize_node(element, d.parameters_, d.form_, rs);
}

deepfw::core::byte_array deep::xml::canonicalization_method::execute(const deep::xml::document doc,
                                                                     deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);
    return canonicalize_node(doc, d.parameters_, d.form_, rs);
}

deep::xml::canonicalization_method& deep::xml::canonicalization_method::operator=(const canonicalization_method &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::xml::canonicalization_method& deep::xml::canonicalization_method::operator=(canonicalization_method &&other)
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
