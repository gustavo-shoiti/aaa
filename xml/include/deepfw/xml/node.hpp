#ifndef __DEEPFW_XML_NODE_HPP_INCLUDED
#define __DEEPFW_XML_NODE_HPP_INCLUDED

#include "deepfw/xml/node_ref.hpp"
#include "deepfw/xml/node_type.hpp"
#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/context_impl.hpp"
#include "deepfw/xml/detail/backend_storage.hpp"

#include "deepfw/core/type_traits.hpp"

#include <string>
#include <iterator>

namespace deepfw {
namespace xml {
namespace detail {

class backend_context;

struct adopt_storage_t {};
struct share_storage_t {};

}

class node;

namespace gambi {

DEEPFW_XMLLIBRARY_PRIVATE void *get_internal_data(deepfw::xml::node &, int);

}

class document;
class element;

class DEEPFW_XMLLIBRARY_PUBLIC node
{
    node(const node &); /* [C++11]: = delete */
    node &operator=(const node &); /* [C++11]: = delete */

public:
    class iterator;
    class const_iterator;
    typedef std::reverse_iterator<iterator> reverse_iterator;
    typedef std::reverse_iterator<const_iterator> const_reverse_iterator;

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

    deepfw::xml::detail::backend_storage &get_storage(); /* [C++11]: noexcept */
    const deepfw::xml::detail::backend_storage &get_storage() const; /* [C++11]: noexcept */

private:
    template <typename T>
    friend class deepfw::xml::node_ref;
    friend class deepfw::xml::detail::node_ref_base;
    friend void *deepfw::xml::gambi::get_internal_data(deepfw::xml::node &, int);

    deepfw::xml::detail::backend_context &ctx_;
    deepfw::xml::detail::backend_storage storage_;
};

class DEEPFW_XMLLIBRARY_PUBLIC node::iterator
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
    friend bool operator==(const iterator &, const iterator &);
    friend bool operator==(const iterator &, const deepfw::xml::node::const_iterator &);
    friend bool operator==(const deepfw::xml::node::const_iterator &, const iterator &);

    iterator(deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_iterator_storage &s);

    deepfw::xml::detail::backend_context *ctx_;
    deepfw::xml::detail::backend_iterator_storage storage_;
};

class DEEPFW_XMLLIBRARY_PUBLIC node::const_iterator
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
    friend bool operator==(const const_iterator &, const const_iterator &);
    friend bool operator==(const const_iterator &, const deepfw::xml::node::iterator &);
    friend bool operator==(const deepfw::xml::node::iterator &, const const_iterator &);

    const_iterator(deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_iterator_storage &s);

    deepfw::xml::node::iterator it_;
};

DEEPFW_XMLLIBRARY_PUBLIC bool operator==(const deepfw::xml::node::iterator &a, const deepfw::xml::node::iterator &b);
DEEPFW_XMLLIBRARY_PUBLIC bool operator!=(const deepfw::xml::node::iterator &a, const deepfw::xml::node::iterator &b);

DEEPFW_XMLLIBRARY_PUBLIC bool operator==(const deepfw::xml::node::iterator &a, const deepfw::xml::node::const_iterator &b);
DEEPFW_XMLLIBRARY_PUBLIC bool operator!=(const deepfw::xml::node::iterator &a, const deepfw::xml::node::const_iterator &b);

DEEPFW_XMLLIBRARY_PUBLIC bool operator==(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::iterator &b);
DEEPFW_XMLLIBRARY_PUBLIC bool operator!=(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::iterator &b);

DEEPFW_XMLLIBRARY_PUBLIC bool operator==(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::const_iterator &b);
DEEPFW_XMLLIBRARY_PUBLIC bool operator!=(const deepfw::xml::node::const_iterator &a, const deepfw::xml::node::const_iterator &b);

/*** node_cast support  ***/

namespace detail {

template <typename T> T *node_cast_impl(deepfw::xml::node *);
template <typename T> const T *node_cast_impl(const deepfw::xml::node *);

template <>
inline deepfw::xml::node *node_cast_impl(deepfw::xml::node *p) { return p; }

template <>
inline const deepfw::xml::node *node_cast_impl(const deepfw::xml::node *p) { return p; }

} /* detail */

template <typename T>
inline typename deepfw::core::enable_if<deepfw::core::is_pointer<T>::value, T>::type node_cast(deepfw::xml::node *n)
{
    if(n == DEEPFW_NULLPTR)
        return DEEPFW_NULLPTR;

    return deepfw::xml::detail::node_cast_impl<typename deepfw::core::remove_cv<typename deepfw::core::remove_pointer<T>::type>::type>(n);
}

template <typename T>
inline typename deepfw::core::enable_if<deepfw::core::is_pointer<T>::value &&
                                        deepfw::core::is_const<typename deepfw::core::remove_pointer<T>::type>::value,
                                        T
       >::type node_cast(const deepfw::xml::node *n)
{
    if(n == DEEPFW_NULLPTR)
        return DEEPFW_NULLPTR;

    return deepfw::xml::detail::node_cast_impl<typename deepfw::core::remove_cv<typename deepfw::core::remove_pointer<T>::type>::type>(n);
}

template <typename T>
inline typename deepfw::core::enable_if<deepfw::core::is_lvalue_reference<T>::value, T>::type node_cast(deepfw::xml::node &n)
{
    /* FIXME: throw bad_cast */
    return *deepfw::xml::node_cast<typename deepfw::core::remove_reference<T>::type *>(&n);
}

template <typename T>
inline typename deepfw::core::enable_if<deepfw::core::is_lvalue_reference<T>::value &&
                                        deepfw::core::is_const<typename deepfw::core::remove_reference<T>::type>::value,
                                        T
       >::type node_cast(const deepfw::xml::node &n)
{
    /* FIXME: throw bad_cast */
    return *deepfw::xml::node_cast<const typename deepfw::core::remove_reference<T>::type *>(&n);
}

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_NODE_HPP_INCLUDED */
