#ifndef DEEP_XML_DETAIL_ELEMENTDATA_HPP_INCLUDED
#define DEEP_XML_DETAIL_ELEMENTDATA_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/namespace_id.hpp"
#include "deepfw/xml/attribute.hpp"
#include "deepfw/xml/node.hpp"

#include "deepfw/core/double_linked_list.hpp"
#include "deepfw/core/result_status.hpp"

#include <string>
#include <vector>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace detail {

class attribute_data;

struct DEEP_XMLLIBRARY_PRIVATE element_data
{
public:
    explicit element_data(deep::xml::element *el, const std::string &name);
    element_data(element_data &&) = delete;
    element_data(const element_data &) = delete;
    ~element_data() = default;

    /* namespace */
    void set_namespace_prefix(deep::xml::detail::namespace_data &ns_data, const std::string &prefix, deepfw::core::result_status &rs);

    std::size_t get_namespace_count() const noexcept;

    deepfw::core::double_linked_list<deep::xml::namespace_id>::iterator get_namespace_begin() noexcept;
    deepfw::core::double_linked_list<deep::xml::namespace_id>::const_iterator get_namespace_begin() const noexcept;

    deepfw::core::double_linked_list<deep::xml::namespace_id>::iterator get_namespace_end() noexcept;
    deepfw::core::double_linked_list<deep::xml::namespace_id>::const_iterator get_namespace_end() const noexcept;

    deepfw::core::double_linked_list<deep::xml::namespace_id>::iterator find_namespace(const std::string &prefix);
    deepfw::core::double_linked_list<deep::xml::namespace_id>::const_iterator find_namespace(const std::string &prefix) const;

    deep::xml::namespace_id *append_namespace(const deep::xml::namespace_id &ns, deepfw::core::result_status &rs);
    deep::xml::namespace_id *prepend_namespace(const deep::xml::namespace_id &ns, deepfw::core::result_status &rs);

    deepfw::core::double_linked_list<deep::xml::namespace_id>::iterator insert_namespace(deepfw::core::double_linked_list<deep::xml::namespace_id>::const_iterator pos,
                                                                                         const deep::xml::namespace_id &ns,
                                                                                         deepfw::core::result_status &rs);

    deepfw::core::double_linked_list<deep::xml::namespace_id>::iterator erase_namespace(deepfw::core::double_linked_list<deep::xml::namespace_id>::const_iterator pos,
                                                                                        deepfw::core::result_status &rs);

    /* attribute */
    void set_attribute_name(deep::xml::detail::attribute_data &attr_data, const std::string &name, deepfw::core::result_status &rs);
    void set_attribute_namespace(deep::xml::detail::attribute_data &attr_data, const deep::xml::namespace_id &ns, deepfw::core::result_status &rs);
    void set_attribute_name_and_namespace(deep::xml::detail::attribute_data &attr_data, const std::string &name, const deep::xml::namespace_id &ns, deepfw::core::result_status &rs);

    std::size_t get_attribute_count() const noexcept;

    deepfw::core::double_linked_list<deep::xml::attribute>::iterator get_attribute_begin() noexcept;
    deepfw::core::double_linked_list<deep::xml::attribute>::const_iterator get_attribute_begin() const noexcept;

    deepfw::core::double_linked_list<deep::xml::attribute>::iterator get_attribute_end() noexcept;
    deepfw::core::double_linked_list<deep::xml::attribute>::const_iterator get_attribute_end() const noexcept;

    deepfw::core::double_linked_list<deep::xml::attribute>::iterator find_attribute(const std::string &name, const std::string &ns_prefix);
    deepfw::core::double_linked_list<deep::xml::attribute>::const_iterator find_attribute(const std::string &name, const std::string &ns_prefix) const;

    deep::xml::attribute *append_attribute(const deep::xml::attribute &attr, deepfw::core::result_status &rs);
    deep::xml::attribute *prepend_attribute(const deep::xml::attribute &attr, deepfw::core::result_status &rs);

    deepfw::core::double_linked_list<deep::xml::attribute>::iterator insert_attribute(deepfw::core::double_linked_list<deep::xml::attribute>::const_iterator pos,
                                                                                      const deep::xml::attribute &attr,
                                                                                      deepfw::core::result_status &rs);

    deepfw::core::double_linked_list<deep::xml::attribute>::iterator erase_attribute(deepfw::core::double_linked_list<deep::xml::attribute>::const_iterator pos,
                                                                                     deepfw::core::result_status &rs);

    /* node */
    std::size_t get_node_count() const noexcept;

    deepfw::core::double_linked_list<deep::xml::node>::iterator get_node_begin() noexcept;
    deepfw::core::double_linked_list<deep::xml::node>::const_iterator get_node_begin() const noexcept;

    deepfw::core::double_linked_list<deep::xml::node>::iterator get_node_end() noexcept;
    deepfw::core::double_linked_list<deep::xml::node>::const_iterator get_node_end() const noexcept;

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

    deepfw::core::double_linked_list<deep::xml::node>::iterator insert_node(deepfw::core::double_linked_list<deep::xml::node>::const_iterator pos, deep::xml::text &&t);
    deepfw::core::double_linked_list<deep::xml::node>::iterator insert_node(deepfw::core::double_linked_list<deep::xml::node>::const_iterator pos, const deep::xml::text &t);
    deepfw::core::double_linked_list<deep::xml::node>::iterator insert_node(deepfw::core::double_linked_list<deep::xml::node>::const_iterator pos, deep::xml::cdata_section &&cdata);
    deepfw::core::double_linked_list<deep::xml::node>::iterator insert_node(deepfw::core::double_linked_list<deep::xml::node>::const_iterator pos, const deep::xml::cdata_section &cdata);
    deepfw::core::double_linked_list<deep::xml::node>::iterator insert_node(deepfw::core::double_linked_list<deep::xml::node>::const_iterator pos, const deep::xml::element &e);

    deepfw::core::double_linked_list<deep::xml::node>::iterator erase_node(deepfw::core::double_linked_list<deep::xml::node>::const_iterator pos);

    /* other things */
    deep::xml::element *get_element() noexcept;
    const deep::xml::element *get_element() const noexcept;

    element_data &operator=(element_data &&) = delete;
    element_data &operator=(const element_data &) = delete;

private:
    friend deep::xml::element;

    void assign(const element_data &other);
    deep::xml::namespace_id *search_best_namespace_match(const deep::xml::namespace_id &ns, deepfw::core::result_status &rs);
    deep::xml::namespace_id *search_best_namespace_match(const deep::xml::namespace_id &ns,
                                                         deepfw::core::double_linked_list<deep::xml::namespace_id>::const_iterator ignored_it,
                                                         deepfw::core::result_status &rs);

    void update_attribute_info(deep::xml::detail::attribute_data &attr_data, const std::string &name, const deep::xml::namespace_id *ns, deepfw::core::result_status &rs);
    bool namespace_pointer_is_being_used(const deep::xml::namespace_id *ns_ptr) const;
    void collect_all_items_using_the_namespace_pointer(const deep::xml::namespace_id *ns_ptr, std::vector<deep::xml::attribute *> &attributes, std::vector<deep::xml::element *> &elements);

    std::string name_;
    deep::xml::element * const element_;
    deep::xml::element *parent_element_;
    deep::xml::namespace_id *associated_namespace_;
    deepfw::core::double_linked_list<deep::xml::node> child_nodes_;
    deepfw::core::double_linked_list<deep::xml::attribute> attributes_;
    deepfw::core::double_linked_list<deep::xml::namespace_id> declared_namespaces_;
};

} /* detail */
DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_DETAIL_ELEMENTDATA_HPP_INCLUDED */
