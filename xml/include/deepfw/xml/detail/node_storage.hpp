#ifndef __DEEPFW_XML_DETAIL_NODE_STORAGE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_NODE_STORAGE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/aligned_storage.hpp"
#include "deepfw/core/type_traits.hpp"

namespace deepfw {
namespace xml {
namespace detail {

struct adopt_storage_t {};
struct share_storage_t {};

struct DEEPFW_XMLLIBRARY_PRIVATE node_storage
{
    typedef void * pointer_type;
    typedef deepfw::core::aligned_storage<sizeof(void *), deepfw::core::alignment_of<void *>::value>::type object_type;

    node_storage();

    union {
        pointer_type ptr_;
        mutable object_type obj_;
    };
};

struct DEEPFW_XMLLIBRARY_PRIVATE node_iterator_storage
{
    typedef void * pointer_type;
    typedef deepfw::core::aligned_storage<sizeof(void *), deepfw::core::alignment_of<void *>::value>::type object_type;

    node_iterator_storage();

    union {
        pointer_type ptr_;
        mutable object_type obj_;
    };
};

} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_NODE_STORAGE_HPP_INCLUDED */
