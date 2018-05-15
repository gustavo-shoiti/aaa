#include "deepfw/redis/tcp_connect.hpp"

namespace  {

struct tcp_connect_data
{
    std::string host;
    std::uint16_t port;
};

}

DEEPFW_DEFINE_PIMPL(deepfw::redis::tcp_connect, tcp_connect_data)

deepfw::redis::tcp_connect::tcp_connect(const std::string &host, std::uint16_t port)
{
    deepfw::core::pimpl::construct_data(this, host, port);
}

deepfw::redis::tcp_connect::~tcp_connect()
{
    deepfw::core::pimpl::destruct_data(this);
}

std::string deepfw::redis::tcp_connect::get_host() const
{
    DEEPFW_D(this);
    return d.host;
}

std::uint16_t deepfw::redis::tcp_connect::get_port() const
{
    DEEPFW_D(this);
    return d.port;
}
