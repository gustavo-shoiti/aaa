#include "deepfw/xml/canonicalization.hpp"
#include "deepfw/xml/status_code.hpp"
#include "deepfw/xml/detail/libxml2/launcher_support.hpp"

#include "deepfw/core/adjust_integral.hpp"

#include <libxml/c14n.h>

#include <memory>

namespace {

struct deep_xml_libxml2_deleter {
    void operator()(xmlDoc *doc) noexcept {
        deep::xml::detail::libxml2::get_functions()->xmlFreeDoc(doc);
    }

    void operator()(xmlOutputBuffer *buffer) noexcept {
        deep::xml::detail::libxml2::get_functions()->xmlOutputBufferClose(buffer);
    }

    void operator()(xmlNodeSet *set) noexcept {
        deep::xml::detail::libxml2::get_functions()->xmlXPathFreeNodeSet(set);
    }
};

struct deep_xml_xmlchararray_deleter {
    void operator()(xmlChar **a) {
        if(a == nullptr)
            return;

        std::size_t count = 0;

        while(a[count] != nullptr)
            delete [] a[count++];

        delete [] a;
    }
};

int deep_xml_write_callback(void *ctx, const char *buffer, int length)
{
    int bytes_written = 0;
    deepfw::core::byte_array *bytes = reinterpret_cast<deepfw::core::byte_array *>(ctx);

    while(bytes_written < length) {
        const auto block_size = deepfw::core::adjust_integral<deepfw::core::byte_array::size_type>(length - bytes_written);

        if(block_size < 1)
            break;

        bytes->insert(bytes->end(), buffer + bytes_written, buffer + bytes_written + block_size);
        bytes_written += block_size;
    }

    return bytes_written;
}

int deep_xml_close_callback(void *)
{
    return 0;
}

bool deep_xml_is_visible_callback_impl(xmlNodeSet *set, xmlNode *node, xmlNode *parent, bool invert)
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
        return deep_xml_is_visible_callback_impl(set, parent, parent->parent, invert);

    return invert;
}

int deep_xml_is_visible_callback(void *user_data, xmlNodePtr node, xmlNodePtr parent)
{
    xmlNodeSetPtr node_set = reinterpret_cast<xmlNodeSetPtr>(user_data);

    if(deep_xml_is_visible_callback_impl(node_set, node, parent, false)) {
        if(deep_xml_is_visible_callback_impl(nullptr, node, parent, true))
            return 1;
    }

    return 0;
}


deepfw::core::byte_array deep_xml_canonicalize_impl(const deepfw::core::byte_array &xml,
                                                    xmlC14NMode mode,
                                                    bool with_comments,
                                                    const std::vector<std::string> &ns_prefixes,
                                                    deepfw::core::result_status &rs)
{
    std::unique_ptr<xmlDoc, deep_xml_libxml2_deleter> doc{deep::xml::detail::libxml2::get_functions()->xmlReadMemory(reinterpret_cast<const char *>(xml.data()),
                                                                                                                     deepfw::core::adjust_integral<int>(xml.size()),
                                                                                                                     nullptr, /* URL */
                                                                                                                     nullptr, /* encoding */
                                                                                                                     0)}; /* options */

    if(doc == nullptr) {
        rs = deep::xml::c14n_status_code::read_error;
        return {};
    }

    xmlNode * const root_node = deep::xml::detail::libxml2::get_functions()->xmlDocGetRootElement(doc.get());

    if(root_node == nullptr) {
        rs = deep::xml::c14n_status_code::root_not_found;
        return {};
    }

    deepfw::core::byte_array canonicalized_xml;
    std::unique_ptr<xmlOutputBuffer, deep_xml_libxml2_deleter> output_buffer{deep::xml::detail::libxml2::get_functions()->xmlOutputBufferCreateIO(deep_xml_write_callback,
                                                                                                                                                  deep_xml_close_callback,
                                                                                                                                                  &canonicalized_xml,
                                                                                                                                                  nullptr)};

    if(output_buffer == nullptr) {
        rs = deep::xml::c14n_status_code::unknown_error;
        rs.set_argument("operation", "xmlOutputBufferCreateIO");
        return {};
    }

    std::unique_ptr<xmlNodeSet, deep_xml_libxml2_deleter> node_set{deep::xml::detail::libxml2::get_functions()->xmlXPathNodeSetCreate(root_node)};

    if(node_set == nullptr) {
        rs = deep::xml::c14n_status_code::unknown_error;
        rs.set_argument("operation", "xmlXPathNodeSetCreate");
        return {};
    }

    std::unique_ptr<xmlChar *[], deep_xml_xmlchararray_deleter> inclusive_ns_prefixes;

    if(!ns_prefixes.empty()) {
        inclusive_ns_prefixes.reset(new xmlChar*[ns_prefixes.size() + 1]);

        inclusive_ns_prefixes[0] = nullptr;

        std::size_t count = 0;

        for(const std::string &pref : ns_prefixes) {
            inclusive_ns_prefixes[count] = new xmlChar[pref.size() + 1];
            inclusive_ns_prefixes[count + 1] = nullptr;

            std::memcpy(inclusive_ns_prefixes[count], pref.data(), pref.size() + 1);

            count++;
        }
    }

    const int c14n_result = deep::xml::detail::libxml2::get_functions()->xmlC14NExecute(doc.get(),
                                                                                        deep_xml_is_visible_callback,
                                                                                        node_set.get(),
                                                                                        mode,
                                                                                        inclusive_ns_prefixes.get(),
                                                                                        with_comments,
                                                                                        output_buffer.get());

    if(c14n_result < 0) {
        rs = deep::xml::c14n_status_code::unknown_error;
        rs.set_argument("operation", "xmlC14NExecute");
        rs.set_argument("code", std::to_string(c14n_result));
        return {};
    }

    return canonicalized_xml;
}

}

struct DEEP_XMLLIBRARY_PRIVATE deep::xml::canonicalization_parameters::version_1_0::data
{
    bool with_comments_ = false;
};

struct DEEP_XMLLIBRARY_PRIVATE deep::xml::canonicalization_parameters::version_1_0_exclusive::data
{
    bool with_comments_ = false;
    std::vector<std::string> inclusive_ns_prefixes_;
};

struct DEEP_XMLLIBRARY_PRIVATE deep::xml::canonicalization_parameters::version_1_1::data
{
    bool with_comments_ = false;
};

/* version 1.0 */
deep::xml::canonicalization_parameters::version_1_0::version_1_0() = default;
deep::xml::canonicalization_parameters::version_1_0::version_1_0(deep::xml::canonicalization_parameters::version_1_0 &&) noexcept = default;
deep::xml::canonicalization_parameters::version_1_0::version_1_0(const deep::xml::canonicalization_parameters::version_1_0 &) = default;
deep::xml::canonicalization_parameters::version_1_0::~version_1_0() = default;

void deep::xml::canonicalization_parameters::version_1_0::set_with_comments(bool c) noexcept
{
    this->impl_->with_comments_ = c;
}

bool deep::xml::canonicalization_parameters::version_1_0::get_with_comments() const noexcept
{
    return this->impl_->with_comments_;
}

deep::xml::canonicalization_parameters::version_1_0 &deep::xml::canonicalization_parameters::version_1_0::operator=(deep::xml::canonicalization_parameters::version_1_0 &&) noexcept = default;
deep::xml::canonicalization_parameters::version_1_0 &deep::xml::canonicalization_parameters::version_1_0::operator=(const deep::xml::canonicalization_parameters::version_1_0 &) = default;

/* version 1.0 exclusive */
deep::xml::canonicalization_parameters::version_1_0_exclusive::version_1_0_exclusive() = default;
deep::xml::canonicalization_parameters::version_1_0_exclusive::version_1_0_exclusive(deep::xml::canonicalization_parameters::version_1_0_exclusive &&) = default;
deep::xml::canonicalization_parameters::version_1_0_exclusive::version_1_0_exclusive(const deep::xml::canonicalization_parameters::version_1_0_exclusive &) = default;
deep::xml::canonicalization_parameters::version_1_0_exclusive::~version_1_0_exclusive() = default;

void deep::xml::canonicalization_parameters::version_1_0_exclusive::set_with_comments(bool c) noexcept
{
    this->impl_->with_comments_ = c;
}

bool deep::xml::canonicalization_parameters::version_1_0_exclusive::get_with_comments() const noexcept
{
    return this->impl_->with_comments_;
}

void deep::xml::canonicalization_parameters::version_1_0_exclusive::set_inclusive_namespace_prefixes(const std::vector<std::string> &prefixes)
{
    this->impl_->inclusive_ns_prefixes_ = prefixes;
}

std::vector<std::string> deep::xml::canonicalization_parameters::version_1_0_exclusive::get_inclusive_namespace_prefixes() const
{
    return this->impl_->inclusive_ns_prefixes_;
}

deep::xml::canonicalization_parameters::version_1_0_exclusive &deep::xml::canonicalization_parameters::version_1_0_exclusive::operator=(deep::xml::canonicalization_parameters::version_1_0_exclusive &&) = default;
deep::xml::canonicalization_parameters::version_1_0_exclusive &deep::xml::canonicalization_parameters::version_1_0_exclusive::operator=(const deep::xml::canonicalization_parameters::version_1_0_exclusive &) = default;

/* version 1.1 */
deep::xml::canonicalization_parameters::version_1_1::version_1_1() = default;
deep::xml::canonicalization_parameters::version_1_1::version_1_1(deep::xml::canonicalization_parameters::version_1_1 &&) noexcept = default;
deep::xml::canonicalization_parameters::version_1_1::version_1_1(const deep::xml::canonicalization_parameters::version_1_1 &) = default;
deep::xml::canonicalization_parameters::version_1_1::~version_1_1() = default;

void deep::xml::canonicalization_parameters::version_1_1::set_with_comments(bool c) noexcept
{
    this->impl_->with_comments_ = c;
}

bool deep::xml::canonicalization_parameters::version_1_1::get_with_comments() const noexcept
{
    return this->impl_->with_comments_;
}

deep::xml::canonicalization_parameters::version_1_1 &deep::xml::canonicalization_parameters::version_1_1::operator=(deep::xml::canonicalization_parameters::version_1_1 &&) noexcept = default;
deep::xml::canonicalization_parameters::version_1_1 &deep::xml::canonicalization_parameters::version_1_1::operator=(const deep::xml::canonicalization_parameters::version_1_1 &) = default;

/* canonicalization */
deepfw::core::byte_array deep::xml::canonicalize(const deepfw::core::byte_array &xml, const deep::xml::canonicalization_parameters::version_1_0 &params, deepfw::core::result_status &rs)
{
    return deep_xml_canonicalize_impl(xml, XML_C14N_1_0, params.get_with_comments(), {}, rs);
}

deepfw::core::byte_array deep::xml::canonicalize(const deepfw::core::byte_array &xml, const deep::xml::canonicalization_parameters::version_1_0_exclusive &params, deepfw::core::result_status &rs)
{
    return deep_xml_canonicalize_impl(xml, XML_C14N_EXCLUSIVE_1_0, params.get_with_comments(), params.get_inclusive_namespace_prefixes(), rs);
}

deepfw::core::byte_array deep::xml::canonicalize(const deepfw::core::byte_array &xml, const deep::xml::canonicalization_parameters::version_1_1 &params, deepfw::core::result_status &rs)
{
    return deep_xml_canonicalize_impl(xml, XML_C14N_1_1, params.get_with_comments(), {}, rs);
}
