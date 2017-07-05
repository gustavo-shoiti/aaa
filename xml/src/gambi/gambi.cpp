#include "deepfw/xml/gambi/gambi.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_data.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/adjust_integral.hpp"

#include <libxml/c14n.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>

#include <cstring>

namespace {

template <typename T> struct internal_node_data_getter;

template <>
struct internal_node_data_getter<deepfw::xml::detail::backend_storage> {
    static inline deepfw::xml::detail::backend_storage &get(deepfw::xml::node &n) {
        return *reinterpret_cast<deepfw::xml::detail::backend_storage *>(deepfw::xml::gambi::get_internal_data(n, 1));
    }

    /* Se der alguma falha de segmentação por aqui verifique se não é por causa do const_cast :) */
    static inline const deepfw::xml::detail::backend_storage &get(const deepfw::xml::node &n) {
        return *reinterpret_cast<deepfw::xml::detail::backend_storage *>(deepfw::xml::gambi::get_internal_data(const_cast<deepfw::xml::node &>(n), 1));
    }
};

template <>
struct internal_node_data_getter<deepfw::xml::detail::backend_context> {
    static inline deepfw::xml::detail::backend_context &get(deepfw::xml::node &n) {
        return *reinterpret_cast<deepfw::xml::detail::backend_context *>(deepfw::xml::gambi::get_internal_data(n, 2));
    }

    /* Se der alguma falha de segmentação por aqui verifique se não é por causa do const_cast :) */
    static inline const deepfw::xml::detail::backend_context &get(const deepfw::xml::node &n) {
        return *reinterpret_cast<deepfw::xml::detail::backend_context *>(deepfw::xml::gambi::get_internal_data(const_cast<deepfw::xml::node &>(n), 1));
    }
};

struct deepfw_gambi_nodeset {
    xmlNodeSet *include_;
    xmlNodeSet *exclude_;
};

static bool deepfw_gambi_c14n_is_visible_callback_impl(xmlNodeSet *set, xmlNode *node, xmlNode *parent, bool invert)
{
    int in_set;

    if(node->type != XML_NAMESPACE_DECL) {
        in_set = xmlXPathNodeSetContains(set, node);
    } else {
        xmlNs ns;

        std::memcpy(&ns, node, sizeof(ns));

        /* this is a libxml hack! check xpath.c for details */
        if((parent != DEEPFW_NULLPTR) && (parent->type == XML_ATTRIBUTE_NODE)) {
            ns.next = reinterpret_cast<xmlNs *>(parent->parent);
        } else {
            ns.next = reinterpret_cast<xmlNs *>(parent);
        }

        /*
         * If the input is an XPath node-set, then the node-set must explicitly
         * contain every node to be rendered to the canonical form.
         */
        in_set = xmlXPathNodeSetContains(set, reinterpret_cast<xmlNode *>(&ns));
    }

    if(in_set)
        return !invert;

    if(parent != DEEPFW_NULLPTR && parent->type == XML_ELEMENT_NODE)
        return deepfw_gambi_c14n_is_visible_callback_impl(set, parent, parent->parent, invert);

    return invert;
}

static int deepfw_gambi_c14n_is_visible_callback(void *ptr, xmlNode *node, xmlNode *parent)
{
    const deepfw_gambi_nodeset * const node_set = reinterpret_cast<deepfw_gambi_nodeset *>(ptr);

    if(node->type == XML_COMMENT_NODE)
        return 0;

    if(deepfw_gambi_c14n_is_visible_callback_impl(node_set->include_, node, parent, false)) {
        if(node_set->exclude_ == DEEPFW_NULLPTR || deepfw_gambi_c14n_is_visible_callback_impl(node_set->exclude_, node, parent, true))
            return 1;
    }

    return 0;
}

static int deepfw_gambi_buffer_write_callback(void *ctx, const char *buffer, int length)
{
    int bytes_written = 0;
    std::string *str = reinterpret_cast<std::string *>(ctx);

    while(bytes_written < length) {
        std::string::size_type block_size = deepfw::core::adjust_integral<std::string::size_type>(length - bytes_written);

        if(block_size < 1)
            break;

        str->append(buffer + bytes_written, block_size);

        bytes_written += block_size;
    }

    return bytes_written;
}

static int deepfw_gambi_buffer_close_callback(void *)
{
    return 0;
}

}

void *deepfw::xml::gambi::get_internal_data(deepfw::xml::node &n, int d)
{
    if(d == 1)
        return &n.storage_;
    else if(d == 2)
        return &n.ctx_;

    return DEEPFW_NULLPTR;
}

std::string deepfw::xml::gambi::canonicalizar_documento(const deepfw::xml::document &doc, const deepfw::xml::element &include_tree, const deepfw::xml::element *exclude_tree)
{
    deepfw::xml::detail::backend::libxml2::const_backend_data_helper doc_data(internal_node_data_getter<deepfw::xml::detail::backend_storage>::get(doc));
    deepfw::xml::detail::backend::libxml2::const_backend_data_helper inctree_data(internal_node_data_getter<deepfw::xml::detail::backend_storage>::get(include_tree));

    deepfw_gambi_nodeset node_set;

    node_set.include_ = xmlXPathNodeSetCreate(inctree_data->node_);

    if(exclude_tree != DEEPFW_NULLPTR) {
        deepfw::xml::detail::backend::libxml2::const_backend_data_helper exctree_data(internal_node_data_getter<deepfw::xml::detail::backend_storage>::get(*exclude_tree));

        node_set.exclude_ = xmlXPathNodeSetCreate(exctree_data->node_);
    } else {
        node_set.exclude_ = DEEPFW_NULLPTR;
    }

    std::string str;

    xmlOutputBuffer *ob = xmlOutputBufferCreateIO(&deepfw_gambi_buffer_write_callback, &deepfw_gambi_buffer_close_callback, &str, DEEPFW_NULLPTR);

    const int c14n_result = xmlC14NExecute(doc_data->document_, &deepfw_gambi_c14n_is_visible_callback, &node_set, XML_C14N_1_0, DEEPFW_NULLPTR, 0, ob);

    xmlOutputBufferClose(ob);
    xmlXPathFreeNodeSet(node_set.include_);

    if(node_set.exclude_ != DEEPFW_NULLPTR)
        xmlXPathFreeNodeSet(node_set.exclude_);

    if(c14n_result < 0)
        return std::string();

    return str;
}
