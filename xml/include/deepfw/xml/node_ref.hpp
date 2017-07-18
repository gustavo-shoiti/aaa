#ifndef __DEEPFW_XML_NODE_REF_HPP_INCLUDED
#define __DEEPFW_XML_NODE_REF_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/node_storage.hpp"
#include "deepfw/xml/node_type.hpp"

#include "deepfw/core/aligned_storage.hpp"
#include "deepfw/core/type_traits.hpp"
#include "deepfw/core/static_assert.hpp"

namespace deepfw {
namespace xml {

class node;
class document;
class element;
class text;
class cdata_section;

namespace detail {

class backend_context;

class DEEPFW_XMLLIBRARY_PUBLIC node_ref_base
{
    typedef deepfw::core::aligned_storage<sizeof(void *) * 4, deepfw::core::alignment_of<void *>::value>::type __storage_type;

public:
    node_ref_base();
    node_ref_base(const node_ref_base &other);
    ~node_ref_base();

    void initialize(deepfw::xml::detail::adopt_storage_t as, deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx);
    void initialize(deepfw::xml::detail::share_storage_t ss, const deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx);
    void initialize(deepfw::xml::detail::adopt_storage_t as, deepfw::xml::node_type expected, deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx);
    void initialize(deepfw::xml::detail::share_storage_t ss, deepfw::xml::node_type expected, const deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx);

    __storage_type &get_obj();
    const __storage_type &get_obj() const;

    node_ref_base &operator=(const node_ref_base &other);

private:
    class impl;

    struct DEEPFW_XMLLIBRARY_PRIVATE __func_table {
        __func_table();

        void (*copy_)(__storage_type *, __storage_type *);
        void (*deleter_)(__storage_type *);
    };

    __func_table func_;
    mutable __storage_type obj_;
};

template <typename T> struct node_type_getter;

template <> struct node_type_getter<deepfw::xml::document> {
    static deepfw::xml::node_type get() {
        return deepfw::xml::node_type::document;
    }
};

template <> struct node_type_getter<deepfw::xml::element> {
    static deepfw::xml::node_type get() {
        return deepfw::xml::node_type::element;
    }
};

template <> struct node_type_getter<deepfw::xml::text> {
    static deepfw::xml::node_type get() {
        return deepfw::xml::node_type::text;
    }
};

template <> struct node_type_getter<deepfw::xml::cdata_section> {
    static deepfw::xml::node_type get() {
        return deepfw::xml::node_type::cdata_section;
    }
};

template <typename T> struct node_base_initializer {
    template <typename U, typename NodeStorage>
    static inline void run(U u, deepfw::xml::detail::node_ref_base *base, NodeStorage &storage, deepfw::xml::detail::backend_context &ctx) {
        base->initialize(u, deepfw::xml::detail::node_type_getter<T>::get(), storage, ctx);
    }
};

template <> struct node_base_initializer<deepfw::xml::node> {
    template <typename U, typename NodeStorage>
    static inline void run(U u, deepfw::xml::detail::node_ref_base *base, NodeStorage &storage, deepfw::xml::detail::backend_context &ctx) {
        base->initialize(u, storage, ctx);
    }
};

}

template <typename T> class node_ref : private deepfw::xml::detail::node_ref_base
{
    DEEPFW_STATIC_ASSERT_CLSBODY((deepfw::core::is_base_of<deepfw::xml::node, T>::value), "T precisa ser uma subclasse de deepfw::xml::node");
    DEEPFW_STATIC_ASSERT_CLSBODY((!deepfw::core::is_pointer<T>::value && !deepfw::core::is_reference<T>::value), "T não pode ser um ponteiro ou referencia");

public:
    node_ref(deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx);
    node_ref(const node_ref &other);

    template <typename U>
    explicit node_ref(U &n, typename deepfw::core::enable_if<
                                deepfw::core::is_base_of<T, U>::value &&
                                (deepfw::core::is_const<T>::value || !deepfw::core::is_const<U>::value)
                            >::type * = DEEPFW_NULLPTR)
    {
        deepfw::xml::detail::node_base_initializer<typename deepfw::core::decay<T>::type>::run(deepfw::xml::detail::share_storage_t(), this, n.get_storage(), n.get_context());
    }

    template <typename U>
    node_ref(const node_ref<U> &other, typename deepfw::core::enable_if<
                                           deepfw::core::is_base_of<T, U>::value &&
                                           (deepfw::core::is_const<T>::value || !deepfw::core::is_const<U>::value)
                                       >::type * = DEEPFW_NULLPTR)
        : deepfw::xml::detail::node_ref_base(other)
    {
    }

    ~node_ref();

    T &get();
    const T &get() const;

    node_ref &operator=(const node_ref &other);

private:
    template <typename U>
    friend class deepfw::xml::node_ref;
};

} /* xml */
} /* deepfw */

template <typename T>
inline deepfw::xml::node_ref<T>::node_ref(deepfw::xml::detail::node_storage &storage, deepfw::xml::detail::backend_context &ctx)
{
    deepfw::xml::detail::node_base_initializer<typename deepfw::core::decay<T>::type>::run(deepfw::xml::detail::adopt_storage_t(), this, storage, ctx);
}

template <typename T>
inline deepfw::xml::node_ref<T>::node_ref(const deepfw::xml::node_ref<T> &other)
    : deepfw::xml::detail::node_ref_base(other)
{
}

template <typename T>
inline deepfw::xml::node_ref<T>::~node_ref()
{
}

template <typename T>
inline T &deepfw::xml::node_ref<T>::get()
{
    return reinterpret_cast<T &>(this->get_obj());
}

template <typename T>
inline const T &deepfw::xml::node_ref<T>::get() const
{
    return reinterpret_cast<const T &>(this->get_obj());
}

template <typename T>
inline deepfw::xml::node_ref<T> &deepfw::xml::node_ref<T>::operator=(const deepfw::xml::node_ref<T> &other)
{
    this->deepfw::xml::detail::node_ref_base::operator=(other);
    return *this;
}

#endif /* __DEEPFW_XML_NODE_REF_HPP_INCLUDED */
