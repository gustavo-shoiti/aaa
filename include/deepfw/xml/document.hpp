#ifndef __DEEP_XML_DOCUMENT_HPP_INCLUDED
#define __DEEP_XML_DOCUMENT_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/xml/node_list.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/result_status.hpp"

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class document
{
    DEEPFW_DECLARE_PIMPL(document)
public:
    document();
    document(const document &other);
    document(document &&other);
    ~document();

    ///void append_child(const element &child);
    ///void append_child(const text &child);
    ///void append_child(const cdata_section &child);

    deep::xml::element * get_root_element();
    const deep::xml::element * get_root_element() const;

    deep::xml::node_list& get_node_list();
    const deep::xml::node_list& get_node_list() const;

    static document load(const deepfw::core::byte_array &bytes, deepfw::core::result_status &rs);
    static deepfw::core::byte_array save(const deep::xml::document &document, deepfw::core::result_status &rs);

    document& operator=(const document &other);
    document& operator=(document &&other);


    deep::xml::node_list::iterator begin();
    deep::xml::node_list::reverse_iterator rbegin();
    deep::xml::node_list::const_iterator cbegin() const;
    deep::xml::node_list::const_reverse_iterator crbegin() const;
    deep::xml::node_list::iterator end();
    deep::xml::node_list::reverse_iterator rend();
    deep::xml::node_list::const_iterator cend() const;
    deep::xml::node_list::const_reverse_iterator crend() const;

    deep::xml::node_list::const_iterator begin() const;
    deep::xml::node_list::const_reverse_iterator rbegin() const;
    deep::xml::node_list::const_iterator end() const;
    deep::xml::node_list::const_reverse_iterator rend() const;

    void remove_node(deep::xml::node * node);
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
};

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_DOCUMENT_HPP_INCLUDED */
