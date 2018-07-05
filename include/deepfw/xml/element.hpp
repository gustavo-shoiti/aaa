#ifndef __DEEP_XML_ELEMENT_HPP_INCLUDED
#define __DEEP_XML_ELEMENT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/xml/text.hpp"
#include "deepfw/xml/cdata_section.hpp"

#include "deepfw/xml/attribute_list.hpp"
#include "deepfw/xml/namespace_list.hpp"
#include "deepfw/xml/node_list.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/result_status.hpp"

#include <functional>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class element
{
    DEEPFW_DECLARE_PIMPL(element)
public:
    explicit element(const std::string &name);
    element(const element &other);
    element(element &&other) noexcept;
    ~element();

    std::string get_name() const;
    void set_name(const std::string &name);

    namespace_list& get_declared_namespaces();
    const namespace_list& get_declared_namespaces() const;

    void set_associated_namespace(const deep::xml::namespace_id * namespace_id);
    void set_associated_namespace(const deep::xml::namespace_list::const_iterator &namespace_id);
    void set_associated_namespace(const std::string &prefix);

    const namespace_id * get_associated_namespace() const;

    //void set_attribute(const attribute &attr);
    //void set_attribute(const std::string &name, const std::string &value, const std::string &ns_prefix = std::string{});

    attribute* get_attribute(const std::string &name, const std::string &ns_prefix = std::string{});
    const attribute* get_attribute(const std::string &name, const std::string &ns_prefix = std::string{}) const;

    attribute_list& get_attribute_list();
    const attribute_list& get_attribute_list() const;

    node_list& get_nodes();
    const node_list& get_nodes() const;

    const deep::xml::element * get_parent() const;

    static deepfw::core::byte_array save(const deep::xml::element &element, deepfw::core::result_status &rs);

    element& operator=(const element &other);
    element& operator=(element &&other);

    element& create_element_child(const std::string &name);
    text& create_text_child(const std::string &value);
    cdata_section& create_cdata_section_child(const std::string &value);

    void traverse_childs(std::function<bool(const deep::xml::node *n)> predicate) const;
    void traverse_childs(std::function<bool(deep::xml::node *n)> predicate);

    deep::xml::namespace_list::iterator begin_declared_namespace();
    deep::xml::namespace_list::reverse_iterator rbegin_declared_namespace();
    deep::xml::namespace_list::const_iterator cbegin_declared_namespace() const;
    deep::xml::namespace_list::const_reverse_iterator crbegin_declared_namespace() const;
    deep::xml::namespace_list::iterator end_declared_namespace();
    deep::xml::namespace_list::reverse_iterator rend_declared_namespace();
    deep::xml::namespace_list::const_iterator cend_declared_namespace() const;
    deep::xml::namespace_list::const_reverse_iterator crend_declared_namespace() const;

    const deep::xml::namespace_id * find_visible_namespace(const std::string &prefix) const;
    deep::xml::namespace_list::iterator find_declared_namespace(const std::string &prefix);
    deep::xml::namespace_list::const_iterator find_declared_namespace(const std::string &prefix) const;
    void remove_namespace(const std::string &prefix = std::string{});
    void erase_namespace(deep::xml::namespace_list::iterator it);
    deep::xml::namespace_list::iterator insert_namespace(deep::xml::namespace_list::iterator pos, deep::xml::namespace_id &&ns);
    deep::xml::namespace_list::iterator insert_namespace(deep::xml::namespace_list::iterator pos, const deep::xml::namespace_id &ns);
    deep::xml::namespace_list::iterator insert_namespace(deep::xml::namespace_list::iterator pos, const std::string &prefix, const std::string &uri);
    void append_namespace(deep::xml::namespace_id &&ns);
    void append_namespace(const deep::xml::namespace_id &ns);
    void append_namespace(const std::string &prefix, const std::string &uri);



    deep::xml::attribute_list::iterator begin_attribute();
    deep::xml::attribute_list::reverse_iterator rbegin_attribute();
    deep::xml::attribute_list::const_iterator cbegin_attribute() const;
    deep::xml::attribute_list::const_reverse_iterator crbegin_attribute() const;
    deep::xml::attribute_list::iterator end_attribute();
    deep::xml::attribute_list::reverse_iterator rend_attribute();
    deep::xml::attribute_list::const_iterator cend_attribute() const;
    deep::xml::attribute_list::const_reverse_iterator crend_attribute() const;

    deep::xml::attribute_list::iterator find_attribute(const std::string &name);
    deep::xml::attribute_list::const_iterator find_attribute(const std::string &name) const;
    void remove_attribute(const std::string &name);
    void erase_attribute(deep::xml::attribute_list::iterator it);
    deep::xml::attribute_list::iterator insert_attribute(deep::xml::attribute_list::iterator pos, deep::xml::attribute &&attr);
    deep::xml::attribute_list::iterator insert_attribute(deep::xml::attribute_list::iterator pos, const deep::xml::attribute &attr);
    deep::xml::attribute_list::iterator insert_attribute(deep::xml::attribute_list::iterator pos, const std::string &name, const std::string &value);
    void append_attribute(deep::xml::attribute &&attr);
    void append_attribute(const deep::xml::attribute &attr);
    void append_attribute(const std::string &name, const std::string &value);



    deep::xml::node_list::iterator begin_nodes();
    deep::xml::node_list::reverse_iterator rbegin_nodes();
    deep::xml::node_list::const_iterator cbegin_nodes() const;
    deep::xml::node_list::const_reverse_iterator crbegin_nodes() const;
    deep::xml::node_list::iterator end_nodes();
    deep::xml::node_list::reverse_iterator rend_nodes();
    deep::xml::node_list::const_iterator cend_nodes() const;
    deep::xml::node_list::const_reverse_iterator crend_nodes() const;

    deep::xml::node_list::iterator find_element(const std::string &name);
    deep::xml::node_list::const_iterator find_element(const std::string &name) const;
    void remove_node(deep::xml::node * node);
    void erase_node(deep::xml::node_list::iterator it);
    deep::xml::node_list::iterator insert_node(deep::xml::node_list::iterator pos, deep::xml::node &&ns);
    deep::xml::node_list::iterator insert_node(deep::xml::node_list::iterator pos, const deep::xml::node &ns);
    deep::xml::node_list::iterator insert_node(deep::xml::node_list::iterator pos, deep::xml::element &&element);
    deep::xml::node_list::iterator insert_node(deep::xml::node_list::iterator pos, const deep::xml::element &element);
    deep::xml::node_list::iterator insert_node(deep::xml::node_list::iterator pos, deep::xml::text &&text);
    deep::xml::node_list::iterator insert_node(deep::xml::node_list::iterator pos, const deep::xml::text &text);
    deep::xml::node_list::iterator insert_node(deep::xml::node_list::iterator pos, deep::xml::cdata_section &&cdata_section);
    deep::xml::node_list::iterator insert_node(deep::xml::node_list::iterator pos, const deep::xml::cdata_section &cdata_section);
    void append_node(deep::xml::node &&ns);
    void append_node(const deep::xml::node &ns);
    void append_node(deep::xml::element &&element);
    void append_node(const deep::xml::element &element);
    void append_node(deep::xml::text &&text);
    void append_node(const deep::xml::text &text);
    void append_node(deep::xml::cdata_section &&cdata_section);
    void append_node(const deep::xml::cdata_section &cdata_section);



    deep::xml::namespace_list::const_iterator begin_declared_namespace() const;
    deep::xml::namespace_list::const_reverse_iterator rbegin_declared_namespace() const;
    deep::xml::namespace_list::const_iterator end_declared_namespace() const;
    deep::xml::namespace_list::const_reverse_iterator rend_declared_namespace() const;

    deep::xml::attribute_list::const_iterator begin_attribute() const;
    deep::xml::attribute_list::const_reverse_iterator rbegin_attribute() const;
    deep::xml::attribute_list::const_iterator end_attribute() const;
    deep::xml::attribute_list::const_reverse_iterator rend_attribute() const;

    deep::xml::node_list::const_iterator begin_nodes() const;
    deep::xml::node_list::const_reverse_iterator rbegin_nodes() const;
    deep::xml::node_list::const_iterator end_nodes() const;
    deep::xml::node_list::const_reverse_iterator rend_nodes() const;

private:
    explicit element(const element &other, const element * parent);
    element(element &&other, const element * parent);
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_ELEMENT_HPP_INCLUDED */
