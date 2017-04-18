#ifndef __DEEPFW_XML_NODE_HPP_INCLUDED
#define __DEEPFW_XML_NODE_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"
#include "deepfw/xml/detail/node_storage.hpp"
#include "deepfw/xml/detail/backend/service_base.hpp"

#include <string>

namespace deepfw {
namespace xml {

class DEEPFW_XMLLIBRARY_PUBLIC node
{
public:
    std::string name() const;
    std::string value() const;

protected:
    node();
    node(const node &other);
    virtual ~node();

    void set_backend_service(deepfw::xml::detail::backend::service_base &svc);

    template <typename BackendService>
    inline BackendService &get_backend_service() {
        return *static_cast<BackendService *>(this->service_backend_);
    }

    template <typename BackendService>
    inline const BackendService &get_backend_service() const {
        return *static_cast<const BackendService *>(this->service_backend_);
    }

    deepfw::xml::detail::node_storage &get_backend_data();
    const deepfw::xml::detail::node_storage &get_backend_data() const;

    node &operator=(const node &other);

private:
    deepfw::xml::detail::node_storage backend_data_;
    deepfw::xml::detail::backend::service_base *service_backend_;
};

} /* xml */
} /* deepfw */

#endif /* __DEEPFW_XML_NODE_HPP_INCLUDED */
