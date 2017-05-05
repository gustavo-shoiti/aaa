#ifndef __DEEPFW_XML_DETAIL_NODE_REF_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_NODE_REF_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/generic_storage.hpp"

#include "deepfw/core/aligned_storage.hpp"

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
class backend_context;
}

class DEEPFW_XMLLIBRARY_PRIVATE node_ref
{
    typedef deepfw::core::aligned_storage<72, 8>::type __storage_type;

    node_ref(const node_ref &); /* [C++11]: delete */
    node_ref &operator=(const node_ref &); /* [C++11]: delete */

public:
    ~node_ref();

    bool owns_reference() const; /* [C++11]: noexcept */

    static node_ref from_storage(deepfw::xml::detail::backend::generic_storage &storage, deepfw::xml::detail::backend::backend_context &ctx);

private:
    node_ref();

    __storage_type obj_;
    void (*deleter_)(void *);
};

} /* detail */
} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_DETAIL_NODE_REF_HPP_INCLUDED */
