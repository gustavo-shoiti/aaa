#ifndef __DEEPFRAMEWORK_XML_NODE_HPP_INCLUDED
#define __DEEPFRAMEWORK_XML_NODE_HPP_INCLUDED

#include <iterator>

namespace deepframework {
namespace xml {

class node;

class node_iterator
{
public:
    typedef std::ptrdiff_t                  difference_type;
    typedef deepframework::xml::node        value_type;
    typedef value_type *                    pointer;
    typedef value_type &                    reference;
    typedef std::bidirectional_iterator_tag iterator_category;

    node_iterator();
//    node_iterator(node_iterator &&);
    node_iterator(const node_iterator &);
    ~node_iterator();

    void swap(node_iterator &);

//    node_iterator &operator=(node_iterator &&);
    node_iterator &operator=(const node_iterator &);
    node_iterator &operator++();
    node_iterator &operator++(int);
    node_iterator &operator--();
    node_iterator &operator--(int);

    pointer operator->();
    reference operator*();
};

void swap(deepframework::xml::node_iterator &a, deepframework::xml::node_iterator &b);

bool operator==(const deepframework::xml::node_iterator &a, const deepframework::xml::node_iterator &b);
bool operator!=(const deepframework::xml::node_iterator &a, const deepframework::xml::node_iterator &b);

class const_node_iterator
{
public:
    typedef std::ptrdiff_t                  difference_type;
    typedef deepframework::xml::node        value_type;
    typedef const value_type *              pointer;
    typedef const value_type &              reference;
    typedef std::bidirectional_iterator_tag iterator_category;

    const_node_iterator();
//    const_node_iterator(const_node_iterator &&);
    const_node_iterator(const const_node_iterator &);
    ~const_node_iterator();

    void swap(const_node_iterator &);

//    const_node_iterator &operator=(const_node_iterator &&);
    const_node_iterator &operator=(const const_node_iterator &);
    const_node_iterator &operator++();
    const_node_iterator &operator++(int);
    const_node_iterator &operator--();
    const_node_iterator &operator--(int);

    pointer operator->();
    reference operator*();
};

void swap(deepframework::xml::const_node_iterator &a, deepframework::xml::const_node_iterator &b);

bool operator==(const deepframework::xml::const_node_iterator &a, const deepframework::xml::const_node_iterator &b);
bool operator!=(const deepframework::xml::const_node_iterator &a, const deepframework::xml::const_node_iterator &b);

class node
{

};

} /* xml */
} /* deepframework */

#endif /* __DEEPFRAMEWORK_XML_NODE_HPP_INCLUDED */
