#ifndef DEEP_XML_ELEMENT_HPP_INCLUDED
#define DEEP_XML_ELEMENT_HPP_INCLUDED

#include "deep/xml/config.hpp"
#include "deep/xml/namespace_id.hpp"
#include "deep/xml/attribute.hpp"
#include "deep/xml/text.hpp"
#include "deep/xml/cdata_section.hpp"
#include "deep/xml/namespace_range.hpp"
#include "deep/xml/attribute_range.hpp"
#include "deep/xml/node_range.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/result/status.hpp"

#include <string>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

struct element_data;

} /* detail */

class DEEPBASE_XML_VISIBILITY_CLASS element
{
public:
    explicit element(const std::string &name);
    element(const std::string &name, const deep::xml::text &child);
    element(const std::string &name, const deep::xml::cdata_section &child);
    element(const element &other);
    ~element();

    std::string get_name() const;
    void set_name(const std::string &name);

    std::string get_contents() const;
    void set_contents(const deep::xml::text &text);
    void set_contents(const deep::xml::cdata_section &cdata);

    deep::xml::element *get_parent_element() noexcept;
    const deep::xml::element *get_parent_element() const noexcept;

    /* namespaces */
    deep::xml::mutable_namespace_range get_namespace_range() & noexcept;
    deep::xml::const_namespace_range get_namespace_range() const & noexcept;

    deep::xml::namespace_id *append_namespace(const deep::xml::namespace_id &ns, deep::core::result::status &rs);
    deep::xml::namespace_id *prepend_namespace(const deep::xml::namespace_id &ns, deep::core::result::status &rs);

    deep::xml::namespace_id *find_namespace(const std::string &prefix);
    const deep::xml::namespace_id *find_namespace(const std::string &prefix) const;

    deep::xml::namespace_id *find_visible_namespace(const std::string &prefix);
    const deep::xml::namespace_id *find_visible_namespace(const std::string &prefix) const;

    deep::xml::namespace_id *find_default_namespace();
    const deep::xml::namespace_id *find_default_namespace() const;

    void set_associated_namespace(const std::string &prefix, deep::core::result::status &rs);
    void set_associated_namespace(const deep::xml::namespace_id &ns, deep::core::result::status &rs);
    deep::xml::namespace_id *get_associated_namespace() noexcept;
    const deep::xml::namespace_id *get_associated_namespace() const noexcept;

    /* attributes */
    deep::xml::mutable_attribute_range get_attribute_range() & noexcept;
    deep::xml::const_attribute_range get_attribute_range() const & noexcept;

    deep::xml::attribute *append_attribute(const deep::xml::attribute &attr, deep::core::result::status &rs);
    deep::xml::attribute *prepend_attribute(const deep::xml::attribute &attr, deep::core::result::status &rs);

    deep::xml::attribute *find_attribute(const std::string &name, const std::string &ns_prefix);
    const deep::xml::attribute *find_attribute(const std::string &name, const std::string &ns_prefix) const;

    /* nodes */
    deep::xml::mutable_node_range get_node_range() & noexcept;
    deep::xml::const_node_range get_node_range() const & noexcept;

    deep::xml::text *append_node(deep::xml::text &&t);
    deep::xml::text *append_node(const deep::xml::text &t);
    deep::xml::cdata_section *append_node(deep::xml::cdata_section &&cdata);
    deep::xml::cdata_section *append_node(const deep::xml::cdata_section &cdata);
    deep::xml::element *append_node(const deep::xml::element &e);

    deep::xml::text *prepend_node(deep::xml::text &&t);
    deep::xml::text *prepend_node(const deep::xml::text &t);
    deep::xml::cdata_section *prepend_node(deep::xml::cdata_section &&cdata);
    deep::xml::cdata_section *prepend_node(const deep::xml::cdata_section &cdata);
    deep::xml::element *prepend_node(const deep::xml::element &e);

    element &operator=(const element &other);

private:
    friend deep::xml::detail::element_data;

    explicit element(const deep::xml::element &other, deep::xml::element *parent);

    deep::core::pimpl::container<deep::xml::detail::element_data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_ELEMENT_HPP_INCLUDED */
