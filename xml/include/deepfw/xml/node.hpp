#ifndef __DEEPFW_XML_NODE_HPP_INCLUDED
#define __DEEPFW_XML_NODE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/context_impl.hpp"
#include "deepfw/xml/detail/backend/generic_storage.hpp"

#include <string>

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {

class backend_context;

}
}

class DEEPFW_XMLLIBRARY_PUBLIC node
{
    node(const node &); /* [C++11]: = delete */
    node &operator=(const node &); /* [C++11]: = delete */

public:
    std::string name() const;
    std::string value() const;

protected:
    explicit node(deepfw::xml::detail::backend::backend_context &c); /* [C++11]: noexcept */
    virtual ~node();

    deepfw::xml::detail::backend::backend_context &get_context() const; /* [C++11]: noexcept */

    deepfw::xml::detail::backend::generic_storage &get_storage(); /* [C++11]: noexcept */
    const deepfw::xml::detail::backend::generic_storage &get_storage() const; /* [C++11]: noexcept */

private:
    deepfw::xml::detail::backend::backend_context &ctx_;
    deepfw::xml::detail::backend::generic_storage storage_;
};

/*
* TODO: template <typename T> T &node_cast(deepfw::xml::node &)
*       template <typename T> const T &node_cast(const deepfw::xml::node &)
*       template <typename T> T *node_cast(deepfw::xml::node *) noexcept
*       template <typename T> const T *node_cast(const deepfw::xml::node *) noexcept
*/

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_NODE_HPP_INCLUDED */
