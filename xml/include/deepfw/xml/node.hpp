#ifndef __DEEPFW_XML_NODE_HPP_INCLUDED
#define __DEEPFW_XML_NODE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/backend/backend_base.hpp"

#include <string>

namespace deepfw {
namespace xml {

class DEEPFW_XMLLIBRARY_PUBLIC node
{
    node(const node &); /* [C++11]: = delete */
    node &operator=(const node &); /* [C++11]: = delete */

public:
    virtual std::string name() const = 0;
    virtual std::string value() const = 0;

protected:
    node();
    explicit node(deepfw::xml::detail::backend::backend_base &b); /* [C++11]: noexcept */
    virtual ~node();

    deepfw::xml::detail::backend::backend_base &get_backend() const; /* [C++11]: noexcept */

private:
    deepfw::xml::detail::backend::backend_base *backend_;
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
