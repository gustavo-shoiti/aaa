#ifndef __DEEPFW_XML_NODE_HPP_INCLUDED
#define __DEEPFW_XML_NODE_HPP_INCLUDED

#include "deepfw/xml/node_ref.hpp"
#include "deepfw/xml/node_type.hpp"
#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/context_impl.hpp"
#include "deepfw/xml/detail/node_storage.hpp"

#include <string>
#include <iterator>
#include <type_traits>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {

class backend_context;

}

class node;

namespace gambi {

DEEPBASE_XMLLIBRARY_HIDDEN void *get_internal_data(deepfw::xml::node &, int);

}

class document;
class element;

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY node
{
public:
    class iterator;
    class const_iterator;
    typedef std::reverse_iterator<iterator> reverse_iterator;
    typedef std::reverse_iterator<const_iterator> const_reverse_iterator;

    node(const node &) = delete;
    node &operator=(const node &) = delete;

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
    std::string value() const;
    deepfw::xml::node_type type() const;

    void append_node(deepfw::xml::node &n);
    void append_node(deepfw::xml::node_ref<deepfw::xml::node> n);

protected:
    explicit node(deepfw::xml::detail::backend_context &c); /* [C++11]: noexcept */
    virtual ~node();

    deepfw::xml::detail::backend_context &get_context() const; /* [C++11]: noexcept */

    deepfw::xml::detail::node_storage &get_storage(); /* [C++11]: noexcept */
    const deepfw::xml::detail::node_storage &get_storage() const; /* [C++11]: noexcept */

private:
    template <typename T>
    friend class deepfw::xml::node_ref;
    friend class deepfw::xml::detail::node_ref_base;
    friend void *deepfw::xml::gambi::get_internal_data(deepfw::xml::node &, int);

    deepfw::xml::detail::node_storage storage_;
    deepfw::xml::detail::backend_context &ctx_;
};

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY node::iterator
{
public:
    typedef int difference_type;
    typedef deepfw::xml::node_ref<deepfw::xml::node> value_type;
    typedef void pointer;
    typedef deepfw::xml::node_ref<deepfw::xml::node> reference;
    typedef std::bidirectional_iterator_tag iterator_category;

    iterator();
    iterator(const iterator &other);
    ~iterator();

    iterator &operator++();
    iterator operator++(int);
    iterator &operator--();
    iterator operator--(int);
    iterator &operator=(const iterator &other);

    reference operator*() const;

private:
    friend class deepfw::xml::node;
    friend DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const iterator &, const iterator &);
    friend DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const iterator &, const deepfw::xml::node::const_iterator &);
    friend DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const deepfw::xml::node::const_iterator &, const iterator &);

    iterator(deepfw::xml::detail::backend_context &c, deepfw::xml::detail::node_iterator_storage &s);

    deepfw::xml::detail::backend_context *ctx_;
    deepfw::xml::detail::node_iterator_storage storage_;
};

class DEEPBASE_XMLLIBRARY_CLASS_VISIBILITY node::const_iterator
{
public:
    typedef int difference_type;
    typedef deepfw::xml::node_ref<const deepfw::xml::node> value_type;
    typedef void pointer;
    typedef deepfw::xml::node_ref<const deepfw::xml::node> reference;
    typedef std::bidirectional_iterator_tag iterator_category;

    const_iterator();
    const_iterator(const deepfw::xml::node::iterator &i);
    const_iterator(const const_iterator &other);
    ~const_iterator();

    const_iterator &operator++();
    const_iterator operator++(int);
    const_iterator &operator--();
    const_iterator operator--(int);
    const_iterator &operator=(const deepfw::xml::node::iterator &i);
    const_iterator &operator=(const const_iterator &other);

    reference operator*() const;

private:
    friend class deepfw::xml::node;
    friend DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const const_iterator &, const const_iterator &);
    friend DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const const_iterator &, const deepfw::xml::node::iterator &);
    friend DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const deepfw::xml::node::iterator &, const const_iterator &);

    const_iterator(deepfw::xml::detail::backend_context &c, deepfw::xml::detail::node_iterator_storage &s);

    deepfw::xml::node::iterator it_;
};

DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const deepfw::xml::node::iterator &a, const deepfw::xml::node::iterator &b);
DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator!=(const deepfw::xml::node::iterator &a, const deepfw::xml::node::iterator &b);

DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const deepfw::xml::node::iterator &a, const deepfw::xml::node::const_iterator &b);
DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator!=(const deepfw::xml::node::iterator &a, const deepfw::xml::node::const_iterator &b);

DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::iterator &b);
DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator!=(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::iterator &b);

DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator==(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::const_iterator &b);
DEEPBASE_XMLLIBRARY_FUNCTION_VISIBILITY bool operator!=(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::const_iterator &b);

/*** node_cast support  ***/

namespace detail {

template <typename T> T *node_cast_impl(deepfw::xml::node *) = delete;
template <typename T> const T *node_cast_impl(const deepfw::xml::node *) = delete;

template <>
inline deepfw::xml::node *node_cast_impl(deepfw::xml::node *p) { return p; }

template <>
inline const deepfw::xml::node *node_cast_impl(const deepfw::xml::node *p) { return p; }

} /* detail */

template <typename T>
inline typename std::enable_if<std::is_pointer<T>::value, T>::type node_cast(deepfw::xml::node *n)
{
    if(n == nullptr)
        return nullptr;

    return deepfw::xml::detail::node_cast_impl<typename std::remove_cv<typename std::remove_pointer<T>::type>::type>(n);
}

template <typename T>
inline typename std::enable_if<std::is_pointer<T>::value &&
                               std::is_const<typename std::remove_pointer<T>::type>::value,
                               T
       >::type node_cast(const deepfw::xml::node *n)
{
    if(n == nullptr)
        return nullptr;

    return deepfw::xml::detail::node_cast_impl<typename std::remove_cv<typename std::remove_pointer<T>::type>::type>(n);
}

template <typename T>
inline typename std::enable_if<std::is_lvalue_reference<T>::value, T>::type node_cast(deepfw::xml::node &n)
{
    /* FIXME: throw bad_cast */
    return *deepfw::xml::node_cast<typename std::remove_reference<T>::type *>(&n);
}

template <typename T>
inline typename std::enable_if<std::is_lvalue_reference<T>::value &&
                               std::is_const<typename std::remove_reference<T>::type>::value,
                               T
       >::type node_cast(const deepfw::xml::node &n)
{
    /* FIXME: throw bad_cast */
    return *deepfw::xml::node_cast<const typename std::remove_reference<T>::type *>(&n);
}

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_NODE_HPP_INCLUDED */
