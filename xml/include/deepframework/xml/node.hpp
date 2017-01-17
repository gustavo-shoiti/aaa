#ifndef __DEEPFRAMEWORK_XML_NODE_HPP_INCLUDED
#define __DEEPFRAMEWORK_XML_NODE_HPP_INCLUDED

#include "deepframework/xml/detail/config.hpp"

#include <libxml/tree.h> /* FIXME: REMOVER TODAS AS REFERENCIAS À LIBXML2 DOS HEADERS */

#include <iterator>
#include <string>

namespace deepframework {
namespace xml {

class DEEPFW_XMLMODULE_PUBLIC node
{
//    node(const node &) DEEPFW_DECL_EQDELETE;
//    node &operator=(const node &) DEEPFW_DECL_EQDELETE;

public:
    class iterator;
    class const_iterator;
    typedef std::reverse_iterator<iterator>         reverse_iterator;
    typedef std::reverse_iterator<const_iterator>   const_reverse_iterator;

    node();
    node(const node &other); /* FIXME: APAGAR O CONSTRUTOR DE CÓPIA */
    virtual ~node();

#if defined(DEEPFW_CXXFEATURE_RVALUEREF)
    node(node &&other);
    node &operator=(node &&other);
#endif

    void swap(node &other);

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

    std::string name() const;

protected:
    explicit node(xmlNode *ptr);

private:
    xmlNode *m_node;
};

class DEEPFW_XMLMODULE_PUBLIC node::iterator
{
public:
    typedef std::ptrdiff_t                  difference_type;
    typedef deepframework::xml::node        value_type;
    typedef value_type *                    pointer;
    typedef value_type &                    reference;
    typedef std::bidirectional_iterator_tag iterator_category;

    iterator();
    iterator(const iterator &other);
    ~iterator();

#if defined(DEEPFW_CXXFEATURE_RVALUEREF)
    iterator(iterator &&);
    iterator &operator=(iterator &&);
#endif

    void swap(iterator &);

    iterator &operator++();
    iterator &operator++(int);
    iterator &operator--();
    iterator &operator--(int);
    iterator &operator=(const iterator &other);

    pointer operator->();
    reference operator*();

    bool operator==(const iterator &other) const;
    bool operator!=(const iterator &other) const;

private:
    friend deepframework::xml::node;

    deepframework::xml::node m_node;
};

class DEEPFW_XMLMODULE_PUBLIC node::const_iterator
{
public:
    typedef std::ptrdiff_t                  difference_type;
    typedef deepframework::xml::node        value_type;
    typedef const value_type *              pointer;
    typedef const value_type &              reference;
    typedef std::bidirectional_iterator_tag iterator_category;

    const_iterator();
    const_iterator(const const_iterator &);
    ~const_iterator();

#if defined(DEEPFW_CXXFEATURE_RVALUEREF)
    const_iterator(const_iterator &&);
    const_iterator &operator=(const_iterator &&);
#endif

    void swap(const_iterator &);

    const_iterator &operator++();
    const_iterator &operator++(int);
    const_iterator &operator--();
    const_iterator &operator--(int);
    const_iterator &operator=(const const_iterator &);

    pointer operator->();
    reference operator*();

    bool operator==(const const_iterator &other) const;
    bool operator!=(const const_iterator &other) const;

private:
    friend deepframework::xml::node;
};

DEEPFW_XMLMODULE_PUBLIC void swap(deepframework::xml::node::iterator &a, deepframework::xml::node::iterator &b);
DEEPFW_XMLMODULE_PUBLIC void swap(deepframework::xml::node::const_iterator &a, deepframework::xml::node::const_iterator &b);

} /* xml */
} /* deepframework */

#endif /* __DEEPFRAMEWORK_XML_NODE_HPP_INCLUDED */
