#ifndef __DEEPFRAMEWORK_XML_DOCUMENT_HPP_INCLUDED
#define __DEEPFRAMEWORK_XML_DOCUMENT_HPP_INCLUDED

#include "deepframework/xml/node.hpp"

#include <string>
#include <iterator>

namespace deepframework {
namespace xml {

class document;

deepframework::xml::document load_document(const std::string &file_name);
deepframework::xml::document load_document(const char *buffer, std::size_t buffer_size);

class document
{
public:
    typedef deepframework::xml::node_iterator       iterator;
    typedef deepframework::xml::const_node_iterator const_iterator;
    typedef std::reverse_iterator<iterator>         reverse_iterator;
    typedef std::reverse_iterator<const_iterator>   const_reverse_iterator;

    document();
    ~document();

    iterator begin();
    const_iterator begin() const;
    const_iterator cbegin() const;

    iterator end();
    const_iterator end() const;
    const_iterator cend() const;

    reverse_iterator rbegin();
    const_reverse_iterator rbegin() const;
    const_reverse_iterator crbegin() const;

    reverse_iterator rend();
    const_reverse_iterator rend() const;
    const_reverse_iterator crend() const;

private:
    friend document deepframework::xml::load_document(const std::string &);
    friend document deepframework::xml::load_document(const char *, std::size_t);

    struct impl;
    impl *m_impl;
};

} /* xml */
} /* deepframework */

#endif /* __DEEPFRAMEWORK_XML_DOCUMENT_HPP_INCLUDED */
