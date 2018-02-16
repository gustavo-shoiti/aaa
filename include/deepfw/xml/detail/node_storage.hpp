#ifndef __DEEPFW_XML_DETAIL_NODE_STORAGE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_NODE_STORAGE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include <type_traits>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {
namespace detail {

struct adopt_storage_t {};
struct share_storage_t {};

struct DEEPBASE_XMLLIBRARY_HIDDEN node_storage
{
    typedef void * pointer_type;
    typedef std::aligned_storage<sizeof(void *), alignof(void *)>::type object_type;

    node_storage();

    union {
        pointer_type ptr_;
        mutable object_type obj_;
    };
};

struct DEEPBASE_XMLLIBRARY_HIDDEN node_iterator_storage
{
    typedef void * pointer_type;
    typedef std::aligned_storage<sizeof(void *), alignof(void *)>::type object_type;

    node_iterator_storage();

    union {
        pointer_type ptr_;
        mutable object_type obj_;
    };
};

} /* detail */
} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_NODE_STORAGE_HPP_INCLUDED */
