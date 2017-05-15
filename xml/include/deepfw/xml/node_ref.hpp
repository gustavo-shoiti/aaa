#ifndef __DEEPFW_XML_NODE_REF_HPP_INCLUDED
#define __DEEPFW_XML_NODE_REF_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/aligned_storage.hpp"
#include "deepfw/core/type_traits.hpp"

namespace deepfw {
namespace xml {

class node;

namespace detail {

class backend_context;
class backend_storage;

}

class DEEPFW_XMLLIBRARY_PUBLIC node_ref
{
public:
    node_ref();
    node_ref(deepfw::xml::detail::backend_storage &storage, deepfw::xml::detail::backend_context &ctx);
    node_ref(const node_ref &other);
    ~node_ref();

    bool owns_reference() const; /* [C++11]: noexcept */

    deepfw::xml::node &get_node();
    const deepfw::xml::node &get_node() const;

    node_ref &operator=(const node_ref &other);

private:
    class impl;
    typedef deepfw::core::aligned_storage<sizeof(void *) * 4, deepfw::core::alignment_of<void *>::value>::type __storage_type;

    struct __func_table {
        __func_table() : copy_(DEEPFW_NULLPTR), deleter_(DEEPFW_NULLPTR) {}

        void (*copy_)(__storage_type *, __storage_type *);
        void (*deleter_)(__storage_type *);
    };

    __func_table func_;
    mutable __storage_type obj_;
};

class DEEPFW_XMLLIBRARY_PUBLIC const_node_ref
{
public:
    const_node_ref();
    const_node_ref(const deepfw::xml::node_ref &r);
    const_node_ref(const const_node_ref &other);
    ~const_node_ref();

    bool owns_reference() const; /* [C++11]: noexcept */

    const deepfw::xml::node &get_node() const;

    const_node_ref &operator=(const deepfw::xml::node_ref &r);
    const_node_ref &operator=(const const_node_ref &other);

private:
    deepfw::xml::node_ref ref_;
};

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_NODE_REF_HPP_INCLUDED */
