#ifndef DEEP_NETWORK_PROXY_HPP_INCLUDED
#define DEEP_NETWORK_PROXY_HPP_INCLUDED

#include "deep/network/config.hpp"

#include "deep/core/pimpl_ptr.hpp"
#include "deep/core/string_view.hpp"
#include "deep/core/utility.hpp"

#include <string>

namespace deep {
namespace network {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_NETWORK_VISIBILITY_CLASS proxy
{
public:
    proxy() noexcept;
    proxy(proxy &&other) noexcept;
    proxy(const proxy &other);
    proxy(deep::core::string_view host, unsigned int port, deep::core::string_view user, deep::core::string_view password);
    ~proxy();

    void swap(proxy &other) noexcept;

    void set_host(deep::core::string_view host);
    std::string get_host() const;

    void set_port(unsigned int port);
    unsigned int get_port() const;

    void set_user(deep::core::string_view user);
    std::string get_user() const;

    void set_password(deep::core::string_view password);
    std::string get_password() const;

    proxy &operator=(proxy &&other) noexcept;
    proxy &operator=(const proxy &other);

private:
    struct data;
    deep::core::pimpl_ptr<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* network */
} /* deep */

namespace std {

inline void swap(deep::network::proxy &a, deep::network::proxy &b) noexcept
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_NETWORK_PROXY_HPP_INCLUDED */
