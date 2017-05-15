#ifndef __DEEPFW_XML_DETAIL_BACKEND_STORAGE_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_STORAGE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

namespace deepfw {
namespace xml {
namespace detail {

struct backend_storage
{
    backend_storage() : data_(DEEPFW_NULLPTR) {}

    void *data_;
};

struct backend_iterator_storage
{
    backend_iterator_storage() : data_(DEEPFW_NULLPTR) {}

    void *data_;
};

} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_STORAGE_HPP_INCLUDED */
