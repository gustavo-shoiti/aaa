#ifndef __DEEPFW_XML_NODE_REF_HPP_INCLUDED
#define __DEEPFW_XML_NODE_REF_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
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
class backend_storage;

class DEEPFW_XMLLIBRARY_PUBLIC node_ref_base
{
    typedef deepfw::core::aligned_storage<sizeof(void *) * 4, deepfw::core::alignment_of<void *>::value>::type __storage_type;

public:
    node_ref_base();
    node_ref_base(const node_ref_base &other);
    ~node_ref_base();

    void initialize(deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx);
    void initialize(deepfw::xml::node_type expected, deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx);

    __storage_type &get_obj();
    const __storage_type &get_obj() const;

    node_ref_base &operator=(const node_ref_base &other);

private:
    class impl;

    struct __func_table {
        __func_table() : copy_(DEEPFW_NULLPTR), deleter_(DEEPFW_NULLPTR) {}

        void (*copy_)(__storage_type *, __storage_type *);
        void (*deleter_)(__storage_type *);
    };

    __func_table func_;
    mutable __storage_type obj_;
};

template <typename T> struct node_base_initializer;

template <> struct node_base_initializer<deepfw::xml::node> {
    static inline void run(deepfw::xml::detail::node_ref_base *base, deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx) {
        base->initialize(storage, ctx);
    }
};

template <> struct node_base_initializer<deepfw::xml::document> {
    static inline void run(deepfw::xml::detail::node_ref_base *base, deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx) {
        base->initialize(deepfw::xml::node_type::document, storage, ctx);
    }
};

template <> struct node_base_initializer<deepfw::xml::element> {
    static inline void run(deepfw::xml::detail::node_ref_base *base, deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx) {
        base->initialize(deepfw::xml::node_type::element, storage, ctx);
    }
};

template <> struct node_base_initializer<deepfw::xml::text> {
    static inline void run(deepfw::xml::detail::node_ref_base *base, deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx) {
        base->initialize(deepfw::xml::node_type::text, storage, ctx);
    }
};

template <> struct node_base_initializer<deepfw::xml::cdata_section> {
    static inline void run(deepfw::xml::detail::node_ref_base *base, deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx) {
        base->initialize(deepfw::xml::node_type::cdata_section, storage, ctx);
    }
};

}

template <typename T> class node_ref : private deepfw::xml::detail::node_ref_base
{
    DEEPFW_STATIC_ASSERT_CLSBODY((deepfw::core::is_base_of<deepfw::xml::node, T>::value), "T precisa ser uma subclasse de deepfw::xml::node");
    DEEPFW_STATIC_ASSERT_CLSBODY((!deepfw::core::is_pointer<T>::value && !deepfw::core::is_reference<T>::value), "T não pode ser um ponteiro ou referencia");

public:
    node_ref(deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx);
    node_ref(const node_ref &other);

    template <typename U>
    explicit node_ref(U &n, typename deepfw::core::enable_if<
                                deepfw::core::is_base_of<T, U>::value &&
                                (deepfw::core::is_const<T>::value || !deepfw::core::is_const<U>::value)
                            >::type * = DEEPFW_NULLPTR)
    {
        deepfw::xml::detail::node_base_initializer<typename deepfw::core::decay<T>::type>::run(this, n.get_storage(), n.get_context());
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
inline deepfw::xml::node_ref<T>::node_ref(deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx)
{
    deepfw::xml::detail::node_base_initializer<typename deepfw::core::decay<T>::type>::run(this, storage, ctx);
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
