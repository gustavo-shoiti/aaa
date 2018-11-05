#ifndef DEEP_NETWORK_PROXY_HPP_INCLUDED
#define DEEP_NETWORK_PROXY_HPP_INCLUDED

#include "deep/network/config.hpp"

#include "deep/core/pimpl.hpp"

#include <string>

namespace deep {
namespace network {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_NETWORK_VISIBILITY_CLASS proxy
{
public:
    proxy(const std::string &host, unsigned int port, const std::string &user, const std::string &password);

    proxy();
    ~proxy();
    proxy(proxy &&other);
    proxy(const proxy &other);
    proxy &operator=(proxy &&other);
    proxy &operator=(const proxy &other);

    void set_host(const std::string host);
    std::string get_host() const;

    void set_port(unsigned int port);
    unsigned int get_port() const;

    void set_user(const std::string &user);
    std::string get_user() const;

    void set_password(const std::string &password);
    std::string get_password() const;

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* network */
} /* deep */

#endif /* DEEP_NETWORK_PROXY_HPP_INCLUDED */
