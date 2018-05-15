#ifndef __DEEPFW_REDIS_TCP_CONNECT_HPP_INCLUDED
#define __DEEPFW_REDIS_TCP_CONNECT_HPP_INCLUDED

#include "deepfw/redis/detail/config.hpp"
#include "deepfw/core/pimpl.hpp"

#include <string>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace redis {

class DEEPFW_REDISLIBRARY_PUBLIC tcp_connect
{
    DEEPFW_DECLARE_PIMPL(tcp_connect)

public:
    tcp_connect() = delete;
    tcp_connect(const std::string &host, std::uint16_t port);
    ~tcp_connect();

    std::string get_host() const;
    std::uint16_t get_port() const;
};

} /* redis */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_REDIS_TCP_CONNECT_HPP_INCLUDED */
